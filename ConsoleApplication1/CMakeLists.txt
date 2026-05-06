cmake_minimum_required(VERSION 3.16)

project(ElectricalStoreGUI VERSION 0.1 LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)

set(PROJECT_SOURCES
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
    Store.cpp
    Store.h
    Tool.cpp
    Tool.h
)

if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
    qt_add_executable(ElectricalStoreGUI
        MANUAL_FINALIZATION
        ${PROJECT_SOURCES}
        res.qrc

    )
else()
    if(ANDROID)
        add_library(ElectricalStoreGUI SHARED
            ${PROJECT_SOURCES}
        )
    else()
        add_executable(ElectricalStoreGUI
            ${PROJECT_SOURCES}
        )
    endif()
endif()

target_link_libraries(ElectricalStoreGUI PRIVATE Qt${QT_VERSION_MAJOR}::Widgets)

set_target_properties(ElectricalStoreGUI PROPERTIES
    MACOSX_BUNDLE_GUI_IDENTIFIER my.example.com
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

include(GNUInstallDirs)
install(TARGETS ElectricalStoreGUI
    BUNDLE DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
)