#!/usr/bin/env python3
"""
Analisis de seguimiento para controladores de multirrotores.

Entrada:
  Uno o varios CSV con las columnas:
    tiempo_s
    x_objetivo_m, y_objetivo_m, z_objetivo_m
    x_real_m, y_real_m, z_real_m
    error_x_m, error_y_m, error_z_m
    error_yaw_rad (opcional)

Ejemplo:
  python3 analizar_controladores.py \
      --pd resultados_pd.csv \
      --pasividad resultados_pasividad.csv \
      --geometrico resultados_geometrico.csv

Salidas:
  resultados_metricas.csv
  tabla_resultados.tex

Las métricas de error se ponderan temporalmente mediante integración
trapezoidal, ya que las muestras pueden estar espaciadas irregularmente.
"""

import argparse
from pathlib import Path
import numpy as np
import pandas as pd

REQUIRED = [
    "tiempo_s",
    "x_objetivo_m", "y_objetivo_m", "z_objetivo_m",
    "x_real_m", "y_real_m", "z_real_m",
]

AXES = ("x", "y", "z")


def time_average(values, time):
    """Promedio temporal de una señal usando integración trapezoidal."""
    values = np.asarray(values, dtype=float)
    time = np.asarray(time, dtype=float)
    duration = time[-1] - time[0]
    if duration <= 0:
        raise ValueError("La duración temporal debe ser positiva.")
    return np.trapz(values, time) / duration


def time_rms(values, time):
    """RMS temporal de una señal."""
    return np.sqrt(time_average(np.asarray(values) ** 2, time))


def weighted_percentile(values, time, percentile):
    """
    Percentil ponderado por duración temporal.
    Cada muestra representa aproximadamente el intervalo entre
    los puntos medios de sus vecinos.
    """
    values = np.asarray(values, dtype=float)
    time = np.asarray(time, dtype=float)

    if len(values) == 1:
        return float(values[0])

    weights = np.empty_like(time)
    weights[0] = (time[1] - time[0]) / 2
    weights[-1] = (time[-1] - time[-2]) / 2
    if len(time) > 2:
        weights[1:-1] = (time[2:] - time[:-2]) / 2

    order = np.argsort(values)
    sorted_values = values[order]
    sorted_weights = weights[order]
    cumulative = np.cumsum(sorted_weights) / np.sum(sorted_weights)
    return float(np.interp(percentile / 100.0, cumulative, sorted_values))


def wrapped_angle(angle):
    """Envuelve un error angular al intervalo [-pi, pi]."""
    return (np.asarray(angle) + np.pi) % (2 * np.pi) - np.pi


def load_and_prepare(csv_path):
    df = pd.read_csv(csv_path)

    missing = [col for col in REQUIRED if col not in df.columns]
    if missing:
        raise ValueError(
            f"{csv_path}: faltan columnas obligatorias: {', '.join(missing)}"
        )

    # Conversión numérica y descarte de filas incompletas en variables esenciales.
    for col in REQUIRED:
        df[col] = pd.to_numeric(df[col], errors="coerce")
    df = df.dropna(subset=REQUIRED).copy()

    if df.empty:
        raise ValueError(f"{csv_path}: no hay filas válidas.")

    # Ordenar por tiempo y eliminar marcas de tiempo duplicadas.
    df = df.sort_values("tiempo_s")
    df = df.drop_duplicates(subset="tiempo_s", keep="last")

    if len(df) < 2:
        raise ValueError(f"{csv_path}: se necesitan al menos dos muestras.")

    time = df["tiempo_s"].to_numpy(dtype=float)
    if np.any(np.diff(time) <= 0):
        raise ValueError(f"{csv_path}: el tiempo debe ser estrictamente creciente.")

    # Se reconstruyen los errores desde posición objetivo - posición real.
    # Esto evita depender del signo o convención de las columnas error_* del CSV.
    errors = {}
    for axis in AXES:
        errors[axis] = (
            df[f"{axis}_objetivo_m"].to_numpy(dtype=float)
            - df[f"{axis}_real_m"].to_numpy(dtype=float)
        )

    return df, time, errors


def analyze(csv_path, controller_name):
    df, time, errors = load_and_prepare(csv_path)
    duration = float(time[-1] - time[0])

    result = {
        "Controlador": controller_name,
        "Archivo": Path(csv_path).name,
        "Muestras": len(df),
        "Duracion_s": duration,
    }

    # Métricas por eje.
    for axis in AXES:
        e = errors[axis]
        result[f"RMSE_{axis}_m"] = time_rms(e, time)
        result[f"MAE_{axis}_m"] = time_average(np.abs(e), time)
        result[f"Bias_{axis}_m"] = time_average(e, time)
        result[f"MaxAbs_{axis}_m"] = float(np.max(np.abs(e)))

    # Error euclidiano tridimensional calculado desde las posiciones.
    error_3d = np.sqrt(
        errors["x"] ** 2 + errors["y"] ** 2 + errors["z"] ** 2
    )
    result["RMSE_3D_m"] = time_rms(error_3d, time)
    result["MAE_3D_m"] = time_average(error_3d, time)
    result["Max_3D_m"] = float(np.max(error_3d))
    result["P95_3D_m"] = weighted_percentile(error_3d, time, 95)

    # Error de yaw: se envuelve para evitar discontinuidades en +/- pi.
    if "error_yaw_rad" in df.columns:
        yaw = pd.to_numeric(df["error_yaw_rad"], errors="coerce").to_numpy()
        valid = np.isfinite(yaw)
        if np.count_nonzero(valid) >= 2:
            yaw_time = time[valid]
            yaw_error = wrapped_angle(yaw[valid])
            result["RMSE_yaw_rad"] = time_rms(yaw_error, yaw_time)
            result["MAE_yaw_rad"] = time_average(np.abs(yaw_error), yaw_time)
            result["MaxAbs_yaw_rad"] = float(np.max(np.abs(yaw_error)))
        else:
            result["RMSE_yaw_rad"] = np.nan
            result["MAE_yaw_rad"] = np.nan
            result["MaxAbs_yaw_rad"] = np.nan
    else:
        result["RMSE_yaw_rad"] = np.nan
        result["MAE_yaw_rad"] = np.nan
        result["MaxAbs_yaw_rad"] = np.nan

    return result


def latex_table(summary, output_path):
    """Genera una tabla LaTeX compacta con RMSE por eje y RMSE 3D."""
    columns = [
        ("Controlador", "Controlador"),
        ("RMSE_x_m", "RMSE X (m)"),
        ("RMSE_y_m", "RMSE Y (m)"),
        ("RMSE_z_m", "RMSE Z (m)"),
        ("RMSE_3D_m", "RMSE 3D (m)"),
    ]

    def fmt(value):
        return "---" if pd.isna(value) else f"{value:.4f}"

    lines = [
        r"\begin{table}[H]",
        r"    \centering",
        r"    \caption{Comparación de los errores de seguimiento en ausencia de viento.}",
        r"    \label{tab:resultados_sin_viento}",
        r"    \begin{tabular}{lrrrr}",
        r"        \hline",
        r"        \textbf{Controlador} & \textbf{RMSE X (m)} & "
        r"\textbf{RMSE Y (m)} & \textbf{RMSE Z (m)} & \textbf{RMSE 3D (m)} \\",
        r"        \hline",
    ]

    for _, row in summary.iterrows():
        name = str(row["Controlador"]).replace("&", r"\&")
        values = [fmt(row[key]) for key, _ in columns[1:]]
        lines.append("        " + name + " & " + " & ".join(values) + r" \\")
    lines += [
        r"        \hline",
        r"    \end{tabular}",
        r"\end{table}",
    ]

    Path(output_path).write_text("\n".join(lines) + "\n", encoding="utf-8")


def main():
    parser = argparse.ArgumentParser(
        description="Calcula métricas de seguimiento a partir de CSV de ROS/Gazebo."
    )
    parser.add_argument("--pd", help="CSV del controlador PD.")
    parser.add_argument("--pasividad", help="CSV del controlador adaptativo basado en pasividad.")
    parser.add_argument("--geometrico", help="CSV del controlador geométrico adaptativo.")
    parser.add_argument(
        "--salida",
        default="resultados_metricas",
        help="Prefijo de los archivos de salida (por defecto: resultados_metricas).",
    )
    args = parser.parse_args()

    inputs = [
        ("PD", args.pd),
        ("Adaptativo basado en pasividad", args.pasividad),
        ("Geométrico adaptativo", args.geometrico),
    ]
    inputs = [(name, path) for name, path in inputs if path]

    if not inputs:
        parser.error("Debes proporcionar al menos uno de los CSV: --pd, --pasividad o --geometrico.")

    results = []
    for name, path in inputs:
        print(f"Analizando {name}: {path}")
        results.append(analyze(path, name))

    summary = pd.DataFrame(results)

    prefix = Path(args.salida)
    csv_output = prefix.with_name(prefix.name + ".csv")
    tex_output = prefix.with_name(prefix.name + ".tex")

    summary.to_csv(csv_output, index=False, float_format="%.8f")
    latex_table(summary, tex_output)

    print("\n========== RESUMEN DE MÉTRICAS ==========")
    display_columns = [
        "Controlador", "RMSE_x_m", "RMSE_y_m", "RMSE_z_m",
        "RMSE_3D_m", "P95_3D_m", "Max_3D_m", "RMSE_yaw_rad",
    ]
    print(summary[display_columns].to_string(index=False, float_format=lambda x: f"{x:.5f}"))

    print(f"\nCSV de métricas: {csv_output.resolve()}")
    print(f"Tabla LaTeX:     {tex_output.resolve()}")


if __name__ == "__main__":
    main()
