# Trello Manager - Sistema de Gestión de Proyectos

Sistema de gestión de proyectos colaborativos estilo Trello/Jira implementado en C++ con Qt.

## Características Principales

- **Tableros Kanban**: Gestión visual de tareas (Pendiente, En Progreso, Completado)
- **Subtareas Anidadas**: Creación de jerarquías de tareas
- **Dependencias**: Validación de dependencias entre tareas
- **Historial de Versiones**: Patrón Memento para rastrear cambios
- **Registro de Actividad**: Log detallado de todas las acciones
- **Notificaciones**: Alertas automáticas de fechas de vencimiento
- **Persistencia JSON**: Guardado automático de proyectos
- **Asignación de Usuarios**: Gestión de equipos y asignaciones
- **Prioridades**: Sistema de priorización de tareas (Alta/Media/Baja)

## Requisitos

- CMake 3.16+
- Qt 5.15+ o Qt 6.x
- Compilador C++17 compatible

## Compilación

```bash
mkdir build && cd build
cmake ..
cmake --build .
```

## Ejecución

```bash
./TrelloManager
```

## Uso Rápido

1. Crear un nuevo proyecto desde el menú Archivo
2. Agregar miembros del equipo al proyecto
3. Crear tableros y tareas usando los botones correspondientes
4. Arrastrar tareas entre columnas o usar menú contextual (clic derecho)
5. Ver historial de cambios desde el menú contextual de cada tarea
6. Guardar proyecto automáticamente o manualmente (Ctrl+S)

## Arquitectura

- **Patrón MVC**: Separación clara entre modelos, vistas y controladores
- **Patrón Singleton**: DataManager y NotificationManager
- **Patrón Memento**: Historial de versiones de tareas
- **Programación Asíncrona**: Monitoreo de notificaciones con QTimer

## Estructura del Proyecto

```
├── CMakeLists.txt
├── include/
│   ├── models/         # Modelos de datos
│   ├── views/          # Interfaces gráficas
│   └── utils/          # Utilidades
└── src/
    ├── models/         # Implementación de modelos
    ├── views/          # Implementación de vistas
    └── utils/          # Implementación de utilidades
```

## Datos

Los proyectos se guardan en: `~/.local/share/TrelloManager/` (Linux/macOS) o `%APPDATA%/TrelloManager/` (Windows)

