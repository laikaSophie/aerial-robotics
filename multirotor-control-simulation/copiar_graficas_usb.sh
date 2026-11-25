#!/bin/bash

set -euo pipefail

# Directorio del repositorio
ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"

# Directorio de imágenes en la USB
DEST="/media/chris/7BEE-F2DE/Servicio Social/Registro de Actividades/Imagenes/Pruebas_controladores"

# Comprobar que la USB está disponible
if [ ! -d "$DEST" ]; then
    echo "ERROR: No se encontró el directorio de destino."
    echo "$DEST"
    exit 1
fi

copiar_grafica() {

    local controlador="$1"
    local condicion="$2"
    local prefijo="$3"
    local nombre="$4"

    local origen="$ROOT/Pruebas/$controlador/$condicion/$nombre.pdf"
    local destino="$DEST/${prefijo}_${condicion,,}_${nombre}.pdf"

    # Sustituir el guion bajo de la condición
    destino="${destino//sin_viento/sin_viento}"
    destino="${destino//con_viento/con_viento}"

    if [ ! -f "$origen" ]; then
        echo "ERROR: No existe $origen"
        return 1
    fi

    cp -v "$origen" "$destino"
}

echo "=========================================="
echo " COPIANDO GRAFICAS VECTORIALES A LA USB"
echo "=========================================="

# Controlador PD
for condicion in Sin_viento Con_viento; do
    copiar_grafica "PD" "$condicion" "PD" "trayectoria_3D"
    copiar_grafica "PD" "$condicion" "PD" "errores_control"
done

# Controlador adaptativo basado en pasividad
for condicion in Sin_viento Con_viento; do
    copiar_grafica "Masa_variable_sin_paquete" "$condicion" "MV" "trayectoria_3D"
    copiar_grafica "Masa_variable_sin_paquete" "$condicion" "MV" "errores_control"
done

# Controlador geométrico adaptativo
for condicion in Sin_viento Con_viento; do
    copiar_grafica "Control_Geometrico_corregido" "$condicion" "CG" "trayectoria_3D"
    copiar_grafica "Control_Geometrico_corregido" "$condicion" "CG" "errores_control"
done

echo
echo "=========================================="
echo " COPIADO COMPLETADO"
echo "=========================================="

echo "Archivos PDF en la USB:"
find "$DEST" -maxdepth 1 -type f -name "*.pdf" | sort

echo
echo "Total de PDF:"
find "$DEST" -maxdepth 1 -type f -name "*.pdf" | wc -l
