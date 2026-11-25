#!/usr/bin/env python3

from pathlib import Path

import matplotlib
matplotlib.use("Agg")

import matplotlib.pyplot as plt
import numpy as np


# ============================================================
# CONFIGURACIÓN
# ============================================================

BASE_DIR = Path(__file__).resolve().parent

CONTROLADORES = [
    "PD",
    "Masa_variable_sin_paquete",
    "Control_Geometrico_corregido",
]

CONDICIONES = [
    "Sin_viento",
    "Con_viento",
]

# Configuración para conservar textos editables en SVG
# y fuentes TrueType en PDF.
matplotlib.rcParams["svg.fonttype"] = "none"
matplotlib.rcParams["pdf.fonttype"] = 42
matplotlib.rcParams["ps.fonttype"] = 42


# ============================================================
# VALIDACIÓN DE DATOS
# ============================================================

COLUMNAS = [
    "tiempo_s",
    "x_objetivo_m",
    "y_objetivo_m",
    "z_objetivo_m",
    "x_real_m",
    "y_real_m",
    "z_real_m",
    "error_x_m",
    "error_y_m",
    "error_z_m",
    "error_yaw_rad",
]


def cargar_datos(archivo):

    datos = np.genfromtxt(
        archivo,
        delimiter=",",
        names=True,
        encoding="utf-8"
    )

    if datos.size == 0:
        raise ValueError(f"El archivo está vacío: {archivo}")

    nombres = datos.dtype.names

    faltantes = [
        columna
        for columna in COLUMNAS
        if columna not in nombres
    ]

    if faltantes:
        raise ValueError(
            f"Faltan columnas en {archivo}: {faltantes}"
        )

    return datos


# ============================================================
# GRÁFICA DE TRAYECTORIA 3D
# ============================================================

def generar_trayectoria(datos, carpeta):

    fig = plt.figure(
        figsize=(10, 8),
        tight_layout=True
    )

    ax = fig.add_subplot(111, projection="3d")

    # Trayectoria objetivo
    ax.plot(
        datos["x_objetivo_m"],
        datos["y_objetivo_m"],
        datos["z_objetivo_m"],
        "b-",
        linewidth=2,
        label="Goal"
    )

    # Posición real: se conserva el muestreo cada 5 puntos
    indices = np.arange(0, len(datos), 5)

    # Se agrega el último punto si no está incluido
    if indices[-1] != len(datos) - 1:
        indices = np.append(indices, len(datos) - 1)

    ax.plot(
        datos["x_real_m"][indices],
        datos["y_real_m"][indices],
        datos["z_real_m"][indices],
        color="forestgreen",
        linestyle="-",
        linewidth=1.5,
        label="Bebop Pose"
    )

    # Marcador de objetivo final
    ax.scatter(
        datos["x_objetivo_m"][-1],
        datos["y_objetivo_m"][-1],
        datos["z_objetivo_m"][-1],
        color="r",
        marker="*",
        s=80,
        label="Current Goal"
    )

    # Marcador de posición final
    ax.scatter(
        datos["x_real_m"][-1],
        datos["y_real_m"][-1],
        datos["z_real_m"][-1],
        color="m",
        marker="D",
        s=60,
        label="Current Pose"
    )

    # Límites de los ejes
    ax.set_xlim([-3, 3])
    ax.set_ylim([-3, 3])
    ax.set_zlim([0, 4])

    # Título y etiquetas
    ax.set_title("3D Trajectory", pad=20)

    ax.set_xlabel("X [m]")
    ax.set_ylabel("Y [m]")
    ax.set_zlabel("Z [m]")

    ax.legend()

    # Exportación vectorial
    fig.savefig(
        carpeta / "trayectoria_3D.pdf",
        format="pdf",
        bbox_inches="tight"
    )

    fig.savefig(
        carpeta / "trayectoria_3D.svg",
        format="svg",
        bbox_inches="tight"
    )

    plt.close(fig)


# ============================================================
# GRÁFICAS DE ERRORES
# ============================================================

def generar_errores(datos, carpeta):

    fig = plt.figure(
        figsize=(10, 8),
        tight_layout=True
    )

    ax_x = fig.add_subplot(221)
    ax_y = fig.add_subplot(222)
    ax_z = fig.add_subplot(223)
    ax_yaw = fig.add_subplot(224)

    tiempo = datos["tiempo_s"]

    # Error en X
    ax_x.plot(
        tiempo,
        datos["error_x_m"],
        "r-",
        label="Error X"
    )

    ax_x.set_title("Error en X")
    ax_x.set_ylabel("Error [m]")
    ax_x.grid(True)
    ax_x.legend()

    # Error en Y
    ax_y.plot(
        tiempo,
        datos["error_y_m"],
        "g-",
        label="Error Y"
    )

    ax_y.set_title("Error en Y")
    ax_y.set_ylabel("Error [m]")
    ax_y.grid(True)
    ax_y.legend()

    # Error en Z
    ax_z.plot(
        tiempo,
        datos["error_z_m"],
        "b-",
        label="Error Z"
    )

    ax_z.set_title("Error en Z")
    ax_z.set_ylabel("Error [m]")
    ax_z.set_xlabel("Tiempo [s]")
    ax_z.grid(True)
    ax_z.legend()

    # Error en Yaw
    ax_yaw.plot(
        tiempo,
        datos["error_yaw_rad"],
        "m-",
        label="Error Yaw"
    )

    ax_yaw.set_title("Error en Yaw")
    ax_yaw.set_ylabel("Error [rad]")
    ax_yaw.set_xlabel("Tiempo [s]")
    ax_yaw.grid(True)
    ax_yaw.legend()

    # Exportación vectorial
    fig.savefig(
        carpeta / "errores_control.pdf",
        format="pdf",
        bbox_inches="tight"
    )

    fig.savefig(
        carpeta / "errores_control.svg",
        format="svg",
        bbox_inches="tight"
    )

    plt.close(fig)


# ============================================================
# PROCESAMIENTO DE LAS SEIS PRUEBAS
# ============================================================

def main():

    total = 0

    for controlador in CONTROLADORES:

        for condicion in CONDICIONES:

            carpeta = BASE_DIR / controlador / condicion

            archivo_csv = carpeta / "datos_vuelo.csv"

            print("\n" + "=" * 60)
            print(f"Controlador: {controlador}")
            print(f"Condición:   {condicion}")
            print("=" * 60)

            if not archivo_csv.exists():
                print(f"ERROR: No se encontró {archivo_csv}")
                continue

            try:

                datos = cargar_datos(archivo_csv)

                generar_trayectoria(datos, carpeta)

                generar_errores(datos, carpeta)

                print("Gráficas generadas correctamente:")
                print("  - trayectoria_3D.pdf")
                print("  - trayectoria_3D.svg")
                print("  - errores_control.pdf")
                print("  - errores_control.svg")

                total += 1

            except Exception as error:

                print(f"ERROR al procesar {archivo_csv}: {error}")

    print("\n" + "=" * 60)
    print(f"PRUEBAS PROCESADAS CORRECTAMENTE: {total}/6")
    print("=" * 60)


if __name__ == "__main__":
    main()
