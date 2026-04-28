cmake_minimum_required(VERSION 3.19)
project(VTKDicomViewer LANGUAGES CXX)

set(Qt6_DIR "C:/Qt/6.11.0/msvc2022_64/lib/cmake/Qt6")
set(VTK_DIR "C:/Wrk/Libs/VTK-install/lib/cmake/vtk-9.5")

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets)
find_package(VTK REQUIRED)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

# IMPORTANT : AVANT qt_add_executable
set(CMAKE_AUTOUIC_SEARCH_PATHS
    ${CMAKE_CURRENT_SOURCE_DIR}/ui
)

qt_standard_project_setup()

qt_add_executable(VTKDicomViewer
    WIN32 MACOSX_BUNDLE

    main.cpp

    app/mainwindow.cpp
    app/mainwindow.h

    core/DicomLoader.cpp
    core/DicomLoader.h

    vtk/interactor/SliceInteractorStyle.cpp
    vtk/interactor/SliceInteractorStyle.h

    vtk/callbacks/MouseMoveCallback.cpp
    vtk/callbacks/MouseMoveCallback.h

    vtk/callbacks/WindowLevelCallback.cpp
    vtk/callbacks/WindowLevelCallback.h

    ui/mainwindow.ui
)

target_include_directories(VTKDicomViewer PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_BINARY_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/app
    ${CMAKE_CURRENT_SOURCE_DIR}/core
    ${CMAKE_CURRENT_SOURCE_DIR}/vtk/interactor
    ${CMAKE_CURRENT_SOURCE_DIR}/vtk/callbacks
)

target_link_libraries(VTKDicomViewer
    PRIVATE
        Qt::Core
        Qt::Widgets
        ${VTK_LIBRARIES}
)

vtk_module_autoinit(
    TARGETS VTKDicomViewer
    MODULES ${VTK_LIBRARIES}
)