cmake_minimum_required(VERSION 3.16)
project(TrelloManager VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 COMPONENTS Core Widgets Gui Network QUIET)
if (NOT Qt6_FOUND)
    find_package(Qt5 5.15 COMPONENTS Core Widgets Gui Network REQUIRED)
endif()

include_directories(${CMAKE_SOURCE_DIR}/include)

set(SOURCES
    src/main.cpp
    src/models/Task.cpp
    src/models/Project.cpp
    src/models/Board.cpp
    src/models/User.cpp
    src/models/ActivityLog.cpp
    src/models/TaskMemento.cpp
    src/utils/DataManager.cpp
    src/utils/NotificationManager.cpp
    src/views/MainWindow.cpp
    src/views/BoardView.cpp
    src/views/TaskDialog.cpp
    src/views/ProjectDialog.cpp
    src/views/ActivityLogDialog.cpp
)

set(HEADERS
    include/models/Task.h
    include/models/Project.h
    include/models/Board.h
    include/models/User.h
    include/models/ActivityLog.h
    include/models/TaskMemento.h
    include/utils/DataManager.h
    include/utils/NotificationManager.h
    include/views/MainWindow.h
    include/views/BoardView.h
    include/views/TaskDialog.h
    include/views/ProjectDialog.h
    include/views/ActivityLogDialog.h
)

add_executable(${PROJECT_NAME} ${SOURCES} ${HEADERS})

if (Qt6_FOUND)
    target_link_libraries(${PROJECT_NAME} PRIVATE Qt6::Core Qt6::Widgets Qt6::Gui Qt6::Network)
else()
    target_link_libraries(${PROJECT_NAME} PRIVATE Qt5::Core Qt5::Widgets Qt5::Gui Qt5::Network)
endif()

set_target_properties(${PROJECT_NAME} PROPERTIES
    WIN32_EXECUTABLE TRUE
    MACOSX_BUNDLE TRUE
)

