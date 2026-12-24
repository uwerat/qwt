################################################################
# Qwt Widget Library
# Copyright (C) 1997   Josef Wilgen
# Copyright (C) 2002   Uwe Rathmann
#
# This library is free software; you can redistribute it and/or
# modify it under the terms of the Qwt License, Version 1.0
################################################################

# CMake-Entsprechung zu qwtconfig.pri:
#
# Die Liste QWT_CONFIG enthält die gleichen Schalter wie in qwtconfig.pri.
# Sie kann beim Konfigurieren z.B. so gesetzt werden:
#
#   cmake -DQWT_CONFIG="QwtDll;QwtPlot;QwtWidgets;QwtExamples" ...
#
# Unterstützte Schalter:
#   QwtDll, QwtPlot, QwtPolar, QwtWidgets, QwtSvg, QwtOpenGL,
#   QwtDesigner, QwtDesignerSelfContained, QwtFramework,
#   QwtExamples, QwtPlayground, QwtTests, QwtPkgConfig

include(GNUInstallDirs)

# Das bisherige qmake-Standardinstallationsverzeichnis beibehalten.
if(CMAKE_INSTALL_PREFIX_INITIALIZED_TO_DEFAULT)
    if(WIN32)
        set(_qwt_default_prefix "C:/Qwt-${PROJECT_VERSION}-dev")
    else()
        set(_qwt_default_prefix "/usr/local/qwt-${PROJECT_VERSION}-dev")
    endif()
    set(CMAKE_INSTALL_PREFIX "${_qwt_default_prefix}"
        CACHE PATH "Installationspräfix für Qwt" FORCE)
endif()

# Qt >= 5.6 (Qt 6 wird ebenfalls unterstützt).
find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Core)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS
    Core
    Gui
    Widgets
    PrintSupport
    Concurrent
)

if(DEFINED QT_VERSION)
    set(QWT_QT_VERSION "${QT_VERSION}")
else()
    set(QWT_QT_VERSION "${Qt${QT_VERSION_MAJOR}Core_VERSION}")
endif()

if(QWT_QT_VERSION VERSION_LESS "5.6.0")
    message(FATAL_ERROR "Qwt benötigt Qt >= 5.6 (gefunden: ${QWT_QT_VERSION})")
endif()

# Qt 6 erfordert C++17; für Qt 5 bleibt es bei C++11.
if(QT_VERSION_MAJOR GREATER_EQUAL 6)
    set(CMAKE_CXX_STANDARD 17)
endif()

# Standardkonfiguration, die qwtconfig.pri entspricht.
if(NOT DEFINED QWT_CONFIG)
    set(_qwt_default_config
        QwtDll
        QwtPlot
        QwtPolar
        QwtWidgets
        QwtSvg
        QwtOpenGL
        QwtDesigner
        QwtExamples
        QwtPlayground
        QwtTests
    )

    if(UNIX)
        list(APPEND _qwt_default_config QwtPkgConfig)
    endif()

    if(WIN32)
        list(APPEND _qwt_default_config QwtDesignerSelfContained)
    endif()

    if(APPLE)
        get_filename_component(_qwt_qt_prefix
            "${Qt${QT_VERSION_MAJOR}_DIR}/../../.." ABSOLUTE)
        if(EXISTS "${_qwt_qt_prefix}/QtCore.framework" OR
           EXISTS "${_qwt_qt_prefix}/lib/QtCore.framework")
            list(APPEND _qwt_default_config QwtFramework)
        endif()
    endif()

    set(QWT_CONFIG "${_qwt_default_config}" CACHE STRING
        "Aktivierte Qwt-Komponenten (qmake-äquivalent zu QWT_CONFIG)")
endif()

# Sowohl Leerzeichen als auch Semikolon/Komma als Trenner akzeptieren.
string(REPLACE " " ";" _qwt_config_list "${QWT_CONFIG}")
string(REPLACE "," ";" _qwt_config_list "${_qwt_config_list}")
list(REMOVE_ITEM _qwt_config_list "")
list(REMOVE_DUPLICATES _qwt_config_list)

# Die Umgebungsvariablen aus qwtconfig.pri weiterhin unterstützen.
if(NOT "$ENV{QWT_NO_EXAMPLES}" STREQUAL "")
    list(REMOVE_ITEM _qwt_config_list QwtExamples)
endif()
if(NOT "$ENV{QWT_NO_PLAYGROUND}" STREQUAL "")
    list(REMOVE_ITEM _qwt_config_list QwtPlayground)
endif()
if(NOT "$ENV{QWT_NO_TESTS}" STREQUAL "")
    list(REMOVE_ITEM _qwt_config_list QwtTests)
endif()

if("QwtDll" IN_LIST _qwt_config_list)
    set(QWT_BUILD_SHARED ON)
else()
    set(QWT_BUILD_SHARED OFF)
endif()

if("QwtPlot" IN_LIST _qwt_config_list)
    set(QWT_ENABLE_PLOT ON)
else()
    set(QWT_ENABLE_PLOT OFF)
endif()

if("QwtPolar" IN_LIST _qwt_config_list)
    set(QWT_ENABLE_POLAR ON)
else()
    set(QWT_ENABLE_POLAR OFF)
endif()

if("QwtWidgets" IN_LIST _qwt_config_list)
    set(QWT_ENABLE_WIDGETS ON)
else()
    set(QWT_ENABLE_WIDGETS OFF)
endif()

if("QwtExamples" IN_LIST _qwt_config_list)
    set(QWT_ENABLE_EXAMPLES ON)
else()
    set(QWT_ENABLE_EXAMPLES OFF)
endif()

if("QwtPlayground" IN_LIST _qwt_config_list)
    set(QWT_ENABLE_PLAYGROUND ON)
else()
    set(QWT_ENABLE_PLAYGROUND OFF)
endif()

if("QwtTests" IN_LIST _qwt_config_list)
    set(QWT_ENABLE_TESTS ON)
else()
    set(QWT_ENABLE_TESTS OFF)
endif()

if("QwtPkgConfig" IN_LIST _qwt_config_list)
    set(QWT_ENABLE_PKGCONFIG ON)
else()
    set(QWT_ENABLE_PKGCONFIG OFF)
endif()

if(QWT_ENABLE_POLAR AND NOT QWT_ENABLE_PLOT)
    message(WARNING
        "QwtPolar benötigt QwtPlot; QwtPolar wird deaktiviert.")
    set(QWT_ENABLE_POLAR OFF)
endif()

# Optionale Qt-Module nur laden, wenn sie in QWT_CONFIG aktiviert sind.
set(QWT_ENABLE_SVG OFF)
if("QwtSvg" IN_LIST _qwt_config_list)
    find_package(Qt${QT_VERSION_MAJOR} QUIET COMPONENTS Svg)
    if(TARGET Qt${QT_VERSION_MAJOR}::Svg)
        set(QWT_ENABLE_SVG ON)
    else()
        message(WARNING
            "QwtSvg ist aktiviert, aber Qt wurde ohne SVG-Unterstützung "
            "gebaut; QwtSvg wird deaktiviert.")
    endif()
endif()

set(QWT_ENABLE_OPENGL OFF)
if("QwtOpenGL" IN_LIST _qwt_config_list)
    set(_qwt_opengl_components OpenGL)
    if(QT_VERSION_MAJOR GREATER_EQUAL 6)
        list(APPEND _qwt_opengl_components OpenGLWidgets)
    endif()

    find_package(Qt${QT_VERSION_MAJOR} QUIET COMPONENTS
        ${_qwt_opengl_components})

    set(_qwt_have_opengl ON)
    foreach(_component IN LISTS _qwt_opengl_components)
        if(NOT TARGET Qt${QT_VERSION_MAJOR}::${_component})
            set(_qwt_have_opengl OFF)
        endif()
    endforeach()

    if(_qwt_have_opengl)
        set(QWT_ENABLE_OPENGL ON)
    else()
        message(WARNING
            "QwtOpenGL ist aktiviert, aber Qt wurde ohne "
            "OpenGL-Unterstützung gebaut; QwtOpenGL wird deaktiviert.")
    endif()
endif()

set(QWT_ENABLE_DESIGNER OFF)
if("QwtDesigner" IN_LIST _qwt_config_list)
    find_package(Qt${QT_VERSION_MAJOR} QUIET COMPONENTS Designer UiPlugin)
    if(TARGET Qt${QT_VERSION_MAJOR}::Designer AND
       TARGET Qt${QT_VERSION_MAJOR}::UiPlugin)
        set(QWT_ENABLE_DESIGNER ON)
    else()
        message(WARNING
            "QwtDesigner ist aktiviert, aber Qt wurde ohne "
            "Designer-Unterstützung gebaut; QwtDesigner wird deaktiviert.")
    endif()
endif()

set(QWT_ENABLE_DESIGNER_SELF_CONTAINED OFF)
if(QWT_ENABLE_DESIGNER AND QWT_BUILD_SHARED AND
   "QwtDesignerSelfContained" IN_LIST _qwt_config_list)
    set(QWT_ENABLE_DESIGNER_SELF_CONTAINED ON)
endif()

set(QWT_USE_FRAMEWORK OFF)
if(APPLE AND QWT_BUILD_SHARED AND "QwtFramework" IN_LIST _qwt_config_list)
    set(QWT_USE_FRAMEWORK ON)
endif()

# Gemeinsame Qt-Bibliotheken für Bibliothek und Designer-Plugin.
set(QWT_QT_LIBRARIES
    Qt${QT_VERSION_MAJOR}::Widgets
    Qt${QT_VERSION_MAJOR}::PrintSupport
    Qt${QT_VERSION_MAJOR}::Concurrent
)

set(QWT_CONFIG_QT_COMPONENTS
    Core
    Gui
    Widgets
    PrintSupport
    Concurrent
)

set(QWT_PKGCONFIG_REQUIRES
    "Qt${QT_VERSION_MAJOR}Widgets"
    "Qt${QT_VERSION_MAJOR}Concurrent"
    "Qt${QT_VERSION_MAJOR}PrintSupport"
)

if(QWT_ENABLE_SVG)
    list(APPEND QWT_QT_LIBRARIES Qt${QT_VERSION_MAJOR}::Svg)
    list(APPEND QWT_CONFIG_QT_COMPONENTS Svg)
    list(APPEND QWT_PKGCONFIG_REQUIRES "Qt${QT_VERSION_MAJOR}Svg")
endif()

if(QWT_ENABLE_OPENGL)
    list(APPEND QWT_QT_LIBRARIES Qt${QT_VERSION_MAJOR}::OpenGL)
    list(APPEND QWT_CONFIG_QT_COMPONENTS OpenGL)
    list(APPEND QWT_PKGCONFIG_REQUIRES "Qt${QT_VERSION_MAJOR}OpenGL")

    if(QT_VERSION_MAJOR GREATER_EQUAL 6)
        list(APPEND QWT_QT_LIBRARIES Qt${QT_VERSION_MAJOR}::OpenGLWidgets)
        list(APPEND QWT_CONFIG_QT_COMPONENTS OpenGLWidgets)
        list(APPEND QWT_PKGCONFIG_REQUIRES
            "Qt${QT_VERSION_MAJOR}OpenGLWidgets")
    endif()
endif()
