cmake_minimum_required(VERSION 3.16)

project(GraphicEngine VERSION 0.1 LANGUAGES CXX)

set(CMAKE_AUTOMOC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)

set(PROJECT_SOURCES
        main.cpp
        mainwindow.cpp
        mainwindow.h
        canvaswidget.h canvaswidget.cpp
        linetool.h linetool.cpp
        selecttool.h selecttool.cpp
        drawengine.h drawengine.cpp
        basetool.h
        shape.h
        lineshape.h lineshape.cpp
        arcshape.h arcshape.cpp
        arctool.h arctool.cpp
        polygonshape.h polygonshape.cpp
        polygontool.h polygontool.cpp
        cliptool.h cliptool.cpp
        rasterfillshape.h rasterfillshape.cpp
        filltool.h filltool.cpp
        beziershape.h beziershape.cpp
        beziertool.h beziertool.cpp
)

if(QT_VERSION_MAJOR EQUAL 6)
    qt_add_executable(GraphicEngine MANUAL_FINALIZATION ${PROJECT_SOURCES})
elseif(ANDROID)
    add_library(GraphicEngine SHARED ${PROJECT_SOURCES})
else()
    add_executable(GraphicEngine ${PROJECT_SOURCES})
endif()

target_link_libraries(GraphicEngine PRIVATE Qt${QT_VERSION_MAJOR}::Widgets)

# Qt for iOS sets MACOSX_BUNDLE_GUI_IDENTIFIER automatically since Qt 6.1.
# If you are developing for iOS or macOS you should consider setting an
# explicit, fixed bundle identifier manually though.
if(${QT_VERSION} VERSION_LESS 6.1.0)
  set(BUNDLE_ID_OPTION MACOSX_BUNDLE_GUI_IDENTIFIER com.example.GraphicEngine)
endif()
set_target_properties(GraphicEngine PROPERTIES
    ${BUNDLE_ID_OPTION}
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

include(GNUInstallDirs)
install(TARGETS GraphicEngine
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

if(QT_VERSION_MAJOR EQUAL 6)
    qt_finalize_executable(GraphicEngine)
endif()

include(CTest)
if(BUILD_TESTING)
    add_executable(CanvasTests tests/canvas_tests.cpp
        canvaswidget.cpp drawengine.cpp rasterfillshape.cpp)
    target_include_directories(CanvasTests PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
    target_link_libraries(CanvasTests PRIVATE Qt${QT_VERSION_MAJOR}::Widgets)
    add_test(NAME CanvasTests COMMAND CanvasTests -platform offscreen)
endif()
