#!/bin/bash

# Script de compilación automática para Trello Manager

echo "======================================"
echo "  Trello Manager - Build Script"
echo "======================================"

# Colores para output
GREEN='\033[0;32m'
RED='\033[0;31m'
YELLOW='\033[1;33m'
NC='\033[0m' # No Color

# Verificar que CMake esté instalado
if ! command -v cmake &> /dev/null; then
    echo -e "${RED}Error: CMake no está instalado${NC}"
    echo "Por favor instale CMake primero"
    exit 1
fi

# Verificar que Qt esté disponible
if ! command -v qmake &> /dev/null; then
    echo -e "${YELLOW}Advertencia: qmake no encontrado en PATH${NC}"
    echo -e "${YELLOW}Asegúrese de que Qt esté instalado correctamente${NC}"
fi

# Crear directorio build si no existe
if [ ! -d "build" ]; then
    echo -e "${GREEN}Creando directorio build...${NC}"
    mkdir build
fi

# Navegar a build
cd build

# Configurar con CMake
echo -e "${GREEN}Configurando proyecto con CMake...${NC}"
cmake ..

if [ $? -ne 0 ]; then
    echo -e "${RED}Error en la configuración de CMake${NC}"
    exit 1
fi

# Compilar
echo -e "${GREEN}Compilando proyecto...${NC}"
cmake --build . -j$(nproc 2>/dev/null || sysctl -n hw.ncpu 2>/dev/null || echo 4)

if [ $? -ne 0 ]; then
    echo -e "${RED}Error en la compilación${NC}"
    exit 1
fi

echo ""
echo -e "${GREEN}======================================"
echo "  Compilación exitosa!"
echo "======================================"
echo ""
echo "Para ejecutar la aplicación:"
echo "  cd build"
echo "  ./TrelloManager"
echo -e "${NC}"

