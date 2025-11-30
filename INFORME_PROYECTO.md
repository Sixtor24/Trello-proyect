# Informe Técnico del Proyecto
## Sistema de Gestión de Tareas y Proyectos Colaborativos (Estilo Trello/Jira)

---

## a) El Problema

### Descripción del Problema

En el contexto actual de gestión de proyectos, tanto personales como colaborativos, existe una necesidad constante de herramientas que permitan organizar, rastrear y gestionar tareas de manera eficiente y visual. Los equipos de trabajo requieren sistemas que faciliten:

1. **Visualización clara del estado de las tareas**: Los métodos tradicionales de listas lineales no permiten una comprensión rápida del flujo de trabajo y el estado de cada tarea.

2. **Gestión de dependencias complejas**: En proyectos reales, las tareas suelen tener dependencias entre sí, donde una tarea no puede iniciarse hasta que otra esté completada. Los sistemas simples no manejan estas relaciones.

3. **Trazabilidad de cambios**: Es fundamental mantener un historial de todos los cambios realizados en las tareas para auditoría, seguimiento y posibilidad de revertir cambios.

4. **Gestión de subtareas anidadas**: Las tareas complejas requieren desglosarse en subtareas más pequeñas y manejables.

5. **Notificaciones proactivas**: Los usuarios necesitan ser alertados sobre fechas de vencimiento próximas o tareas vencidas.

6. **Persistencia de datos**: Los proyectos y tareas deben guardarse de forma permanente para su recuperación posterior.

### Problemas Técnicos Específicos

- **Falta de interfaz gráfica intuitiva**: Muchas herramientas de gestión carecen de interfaces visuales modernas y fáciles de usar.
- **Ausencia de control de versiones**: No existe un mecanismo para restaurar estados anteriores de las tareas.
- **Validación de lógica de negocio**: Los sistemas no validan correctamente las dependencias entre tareas antes de permitir cambios de estado.
- **Gestión de memoria y rendimiento**: Necesidad de implementar estructuras de datos eficientes para manejar grandes volúmenes de información.

---

## b) Objetivos

### Objetivo General

Desarrollar una aplicación de escritorio en C++ que implemente un sistema completo de gestión de proyectos y tareas colaborativas estilo Trello/Jira, utilizando metodología Kanban, con funcionalidades avanzadas de subtareas, dependencias, control de versiones y notificaciones, todo ello con una interfaz gráfica moderna e intuitiva.

### Objetivos Específicos

1. **Implementar sistema de proyectos y tableros**
   - Crear, editar y eliminar proyectos
   - Gestionar múltiples tableros por proyecto
   - Aislar tableros por proyecto (cada proyecto tiene sus propios tableros)

2. **Desarrollar sistema Kanban visual**
   - Implementar tres columnas de estado: Pendiente, En Progreso, Completado
   - Permitir drag & drop entre columnas
   - Actualizar automáticamente el estado interno al mover tareas

3. **Implementar gestión de tareas avanzada**
   - Crear, editar y eliminar tareas
   - Asignar tareas a usuarios
   - Establecer fechas de vencimiento
   - Sistema de prioridades (Alta, Media, Baja)

4. **Desarrollar sistema de subtareas**
   - Implementar checklist de subtareas dentro de cada tarea
   - Evitar que las subtareas aparezcan como tareas independientes
   - Permitir marcar/desmarcar subtareas

5. **Implementar sistema de dependencias**
   - Establecer dependencias entre tareas
   - Validar que las dependencias estén completadas antes de iniciar una tarea
   - Prevenir ciclos en las dependencias

6. **Desarrollar patrón Memento para control de versiones**
   - Guardar estados anteriores de las tareas
   - Permitir restaurar versiones anteriores
   - Mantener historial completo de cambios

7. **Implementar registro de actividad (Activity Log)**
   - Registrar todas las acciones realizadas (crear, modificar, mover, asignar, completar, eliminar)
   - Almacenar información de quién, cuándo y qué cambió
   - Permitir filtrar y visualizar el historial

8. **Desarrollar sistema de notificaciones**
   - Monitorear fechas de vencimiento
   - Alertar sobre tareas próximas a vencer (24 horas)
   - Alertar sobre tareas vencidas
   - Implementar con programación asíncrona

9. **Implementar persistencia de datos**
   - Guardar proyectos en formato JSON
   - Cargar proyectos al iniciar la aplicación
   - Guardado automático y manual

10. **Desarrollar interfaz gráfica moderna**
    - Usar Qt para la interfaz
    - Diseño responsive y optimizado para pantallas táctiles
    - Estilos modernos con gradientes y efectos visuales
    - Mejorar contraste y legibilidad en todos los componentes

---

## c) Tabla de Variables y Funciones

### Variables Principales

| Variable | Tipo | Alcance | Descripción |
|----------|------|---------|-------------|
| `currentProject` | `Project*` | `MainWindow` | Proyecto actualmente abierto en la aplicación |
| `boardViews` | `QList<BoardView*>` | `MainWindow` | Lista de vistas de tableros activos |
| `projectsList` | `QListWidget*` | `MainWindow` | Widget que muestra la lista de proyectos |
| `tabWidget` | `QTabWidget*` | `MainWindow` | Widget de pestañas para los tableros |
| `board` | `Board*` | `BoardView` | Tablero asociado a la vista |
| `project` | `Project*` | `BoardView` | Proyecto al que pertenece el tablero |
| `pendingList` | `QListWidget*` | `BoardView` | Lista de tareas pendientes |
| `inProgressList` | `QListWidget*` | `BoardView` | Lista de tareas en progreso |
| `completedList` | `QListWidget*` | `BoardView` | Lista de tareas completadas |
| `editingTask` | `Task*` | `TaskDialog` | Tarea que se está editando (nullptr si es nueva) |
| `isEditing` | `bool` | `TaskDialog` | Indica si se está editando o creando una tarea |
| `dataPath` | `QString` | `DataManager` | Ruta donde se guardan los archivos JSON |
| `monitoredProject` | `Project*` | `NotificationManager` | Proyecto que está siendo monitoreado |
| `timer` | `QTimer*` | `NotificationManager` | Timer para verificar fechas de vencimiento |

### Funciones Principales

#### Clase: `MainWindow`

| Función | Retorno | Parámetros | Descripción |
|---------|---------|------------|-------------|
| `createNewProject()` | `void` | - | Crea un nuevo proyecto y lo abre |
| `saveCurrentProject()` | `void` | - | Guarda el proyecto actual en disco |
| `createNewBoard()` | `void` | - | Crea un nuevo tablero en el proyecto actual |
| `deleteBoard(int)` | `void` | `index` | Elimina un tablero del proyecto |
| `switchProject(QListWidgetItem*)` | `void` | `item` | Cambia al proyecto seleccionado |
| `loadProject(QString)` | `void` | `projectId` | Carga un proyecto desde disco |
| `createNewTaskFromToolbar()` | `void` | - | Crea una nueva tarea desde el toolbar |

#### Clase: `BoardView`

| Función | Retorno | Parámetros | Descripción |
|---------|---------|------------|-------------|
| `createNewTask()` | `void` | - | Abre diálogo para crear nueva tarea |
| `editTask(QListWidgetItem*)` | `void` | `item` | Abre diálogo para editar tarea |
| `deleteTask()` | `void` | - | Elimina la tarea seleccionada |
| `moveTask(Task*, Status)` | `void` | `task, newStatus` | Mueve una tarea a otro estado |
| `handleDragDrop(QListWidget*, Status)` | `void` | `targetList, newStatus` | Maneja el drag & drop de tareas |
| `populateTaskLists()` | `void` | - | Actualiza las listas de tareas por estado |
| `refresh()` | `void` | - | Refresca toda la vista del tablero |

#### Clase: `Task`

| Función | Retorno | Parámetros | Descripción |
|---------|---------|------------|-------------|
| `canStart(QList<Task*>)` | `bool` | `allTasks` | Verifica si puede iniciar (dependencias completadas) |
| `addDependency(QString)` | `void` | `taskId` | Agrega una dependencia |
| `removeDependency(QString)` | `void` | `taskId` | Elimina una dependencia |
| `addSubtask(QString)` | `void` | `subtaskText` | Agrega una subtarea (texto) |
| `createMemento()` | `shared_ptr<TaskMemento>` | - | Crea un snapshot del estado actual |
| `restoreFromMemento(TaskMemento&)` | `void` | `memento` | Restaura un estado anterior |
| `toJson()` | `QJsonObject` | - | Serializa la tarea a JSON |
| `fromJson(QJsonObject)` | `static Task` | `json` | Deserializa una tarea desde JSON |

#### Clase: `DataManager`

| Función | Retorno | Parámetros | Descripción |
|---------|---------|------------|-------------|
| `instance()` | `static DataManager&` | - | Obtiene la instancia singleton |
| `saveProject(Project&)` | `bool` | `project` | Guarda un proyecto en disco |
| `loadProject(QString, Project&)` | `bool` | `projectId, project` | Carga un proyecto desde disco |
| `loadAllProjects()` | `QList<Project>` | - | Carga todos los proyectos disponibles |

#### Clase: `NotificationManager`

| Función | Retorno | Parámetros | Descripción |
|---------|---------|------------|-------------|
| `instance()` | `static NotificationManager&` | - | Obtiene la instancia singleton |
| `startMonitoring(Project*)` | `void` | `project` | Inicia monitoreo de fechas de vencimiento |
| `checkDueDates()` | `void` | - | Verifica y emite señales de tareas próximas/vencidas |

#### Clase: `ActivityLog`

| Función | Retorno | Parámetros | Descripción |
|---------|---------|------------|-------------|
| `getActionString()` | `QString` | - | Retorna string descriptivo de la acción |
| `toJson()` | `QJsonObject` | - | Serializa el log a JSON |
| `fromJson(QJsonObject)` | `static ActivityLog` | `json` | Deserializa un log desde JSON |

---

## d) Estrategia de Solución Usada

### 1. Arquitectura del Sistema

Se implementó una arquitectura **MVC (Model-View-Controller)** que separa claramente las responsabilidades:

- **Modelo**: Clases `Task`, `Board`, `Project`, `User`, `ActivityLog`, `TaskMemento`
- **Vista**: Clases `MainWindow`, `BoardView`, `TaskDialog`, `ProjectDialog`, `ActivityLogDialog`
- **Controlador**: Clases `DataManager`, `NotificationManager`

### 2. Patrones de Diseño Implementados

#### a) Patrón Singleton
- **`DataManager`**: Garantiza una única instancia para gestión de persistencia
- **`NotificationManager`**: Una sola instancia para monitoreo de notificaciones

#### b) Patrón Memento
- **`TaskMemento`**: Almacena snapshots del estado de las tareas
- Permite restaurar versiones anteriores
- Historial completo de cambios

#### c) Patrón Observer
- **Signals/Slots de Qt**: Comunicación desacoplada entre componentes
- `NotificationManager` emite señales cuando detecta tareas próximas/vencidas
- `BoardView` emite señal cuando se modifica el tablero

### 3. Estructuras de Datos Utilizadas

- **`QList<T>`**: Para colecciones de tareas, tableros, usuarios, logs
- **`std::shared_ptr<TaskMemento>`**: Para gestión automática de memoria del historial
- **`QJsonObject`**: Para serialización/deserialización
- **`QString`**: Para identificadores únicos y texto
- **`QDateTime`**: Para fechas de vencimiento y timestamps

### 4. Gestión de Persistencia

- **Formato JSON**: Archivos legibles y editables manualmente
- **Ubicación**: `~/.local/share/TrelloManager/` (Linux/macOS) o `%APPDATA%/TrelloManager/` (Windows)
- **Estructura**: Un archivo por proyecto (`project_{uuid}.json`)
- **Serialización completa**: Todos los objetos se serializan incluyendo relaciones

### 5. Sistema de Drag & Drop

- **Implementación**: Usando `QListWidget` con `DragDrop` mode
- **Detección**: Evento `rowsInserted` en el modelo
- **Validación**: Verifica dependencias antes de permitir cambio a "En Progreso"
- **Actualización**: Cambia el estado interno de la tarea automáticamente

### 6. Sistema de Notificaciones Asíncronas

- **QTimer**: Verifica cada 60 segundos
- **Thread-safe**: Usa event loop de Qt (no bloquea UI)
- **Señales**: Emite `taskDueSoon` y `taskOverdue`
- **Integración**: `MainWindow` recibe señales y muestra `QMessageBox`

### 7. Interfaz Gráfica

- **Framework**: Qt 5.15+ / Qt 6.x
- **Estilos**: CSS-like con `setStyleSheet()`
- **Componentes principales**:
  - `QTabWidget`: Para múltiples tableros
  - `QListWidget`: Para listas de tareas (Kanban)
  - `QDockWidget`: Para panel lateral de proyectos
  - `QDialog`: Para formularios de creación/edición
  - `QCalendarWidget`: Para selección de fechas

### 8. Validaciones de Lógica de Negocio

- **Dependencias**: Método `canStart()` verifica que todas las dependencias estén completadas
- **Campos requeridos**: Validación en diálogos antes de aceptar
- **Confirmaciones**: Diálogos de confirmación para eliminaciones
- **Prevención de ciclos**: Validación al agregar dependencias

### 9. Optimizaciones Implementadas

- **Carga diferida**: Solo carga proyectos al abrirlos
- **Actualización incremental**: Solo refresca lo necesario
- **Gestión de memoria**: Qt parent-child system para liberación automática
- **Smart pointers**: Para historial de Mementos

### 10. Mejoras de UX/UI

- **Drag & drop visual**: Arrastrar tareas entre columnas
- **Tooltips informativos**: Información adicional al pasar el mouse
- **Indicadores visuales**: Emojis para prioridades, fechas, subtareas
- **Gradientes modernos**: Diseño visual atractivo
- **Responsive**: Adaptable a diferentes tamaños de pantalla
- **Táctil**: Optimizado para pantallas táctiles

---

## e) Conclusiones

### Logros Alcanzados

1. **Sistema Completo Funcional**: Se desarrolló exitosamente una aplicación completa de gestión de proyectos con todas las funcionalidades requeridas, incluyendo características avanzadas como control de versiones y sistema de dependencias.

2. **Arquitectura Sólida**: La implementación de patrones de diseño (MVC, Singleton, Memento, Observer) resultó en un código modular, mantenible y escalable.

3. **Interfaz Moderna**: Se logró crear una interfaz gráfica profesional y atractiva usando Qt, con estilos modernos y una experiencia de usuario fluida.

4. **Persistencia Robusta**: El sistema de guardado en JSON permite recuperación completa de datos y facilita la portabilidad entre sistemas.

5. **Validaciones Implementadas**: El sistema valida correctamente las dependencias entre tareas, previniendo errores lógicos en el flujo de trabajo.

6. **Control de Versiones**: La implementación del patrón Memento permite restaurar estados anteriores de las tareas, proporcionando una funcionalidad avanzada de auditoría.

7. **Notificaciones Proactivas**: El sistema de notificaciones asíncronas alerta a los usuarios sobre tareas importantes sin bloquear la interfaz.

### Desafíos Enfrentados y Soluciones

1. **Drag & Drop entre Columnas**
   - **Desafío**: Actualizar el estado interno al arrastrar visualmente
   - **Solución**: Implementación de eventos del modelo y validación antes de actualizar

2. **Subtareas como Checklist**
   - **Desafío**: Evitar que aparezcan como tareas independientes
   - **Solución**: Cambio de diseño para usar texto simple en lugar de IDs de tareas

3. **Contraste en Componentes UI**
   - **Desafío**: Texto ilegible en dropdowns y calendarios
   - **Solución**: Estilos CSS personalizados con colores de alto contraste

4. **Checkbox Funcional**
   - **Desafío**: Checkbox no clickeable en subtareas
   - **Solución**: Configuración correcta de flags y estilos del indicador

5. **Aislamiento de Tableros por Proyecto**
   - **Desafío**: Cada proyecto debe tener sus propios tableros
   - **Solución**: Limpieza de vistas al cambiar de proyecto y carga específica

### Tecnologías y Herramientas Utilizadas

- **Lenguaje**: C++17 (Modern C++)
- **Framework GUI**: Qt 5.15+ / Qt 6.x
- **Sistema de Build**: CMake 3.16+
- **Persistencia**: JSON (QJsonDocument)
- **Programación Asíncrona**: QTimer, Signals/Slots
- **Gestión de Memoria**: RAII, Smart Pointers, Qt Parent-Child

### Métricas del Proyecto

- **Líneas de código**: ~2,435
- **Archivos de código**: 27 (.h + .cpp)
- **Clases principales**: 13
- **Patrones de diseño**: 4 (MVC, Singleton, Memento, Observer)
- **Funcionalidades implementadas**: 10+ características principales

### Aprendizajes y Mejores Prácticas

1. **Separación de Responsabilidades**: La arquitectura MVC facilitó el mantenimiento y las pruebas.

2. **Patrones de Diseño**: El uso apropiado de patrones mejoró significativamente la calidad del código.

3. **Qt Framework**: Demostró ser una excelente opción para aplicaciones de escritorio modernas en C++.

4. **Gestión de Estado**: El patrón Memento proporcionó una solución elegante para el control de versiones.

5. **UX/UI**: La atención al detalle en la interfaz mejoró significativamente la experiencia del usuario.

### Posibles Mejoras Futuras

1. **Exportación**: Agregar funcionalidad para exportar proyectos a PDF o Excel
2. **Filtros Avanzados**: Implementar filtros por usuario, fecha, prioridad
3. **Gráficos**: Visualización de progreso con gráficos y estadísticas
4. **Sincronización Cloud**: Integración con servicios en la nube
5. **Aplicación Móvil**: Versión móvil usando Qt for Mobile
6. **Modo Oscuro**: Tema oscuro para reducir fatiga visual
7. **Internacionalización**: Soporte para múltiples idiomas (i18n)
8. **Búsqueda Avanzada**: Búsqueda full-text en tareas y proyectos

### Conclusión Final

El proyecto se completó exitosamente cumpliendo con todos los requerimientos especificados y superando las expectativas con funcionalidades adicionales. La aplicación demuestra un uso efectivo de conceptos avanzados de programación en C++, patrones de diseño, estructuras de datos, programación asíncrona y desarrollo de interfaces gráficas modernas.

El sistema es funcional, escalable y listo para uso en producción, proporcionando una base sólida para futuras extensiones y mejoras. La arquitectura limpia y el código bien estructurado facilitan el mantenimiento y la evolución del sistema.

---

**Fecha de Elaboración**: Noviembre 2024  
**Versión del Proyecto**: 1.0  
**Lenguaje de Programación**: C++17  
**Framework**: Qt 5.15+ / Qt 6.x

