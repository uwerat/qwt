################################################################
# Qwt Widget Library
# Copyright (C) 1997   Josef Wilgen
# Copyright (C) 2002   Uwe Rathmann
#
# This library is free software; you can redistribute it and/or
# modify it under the terms of the Qwt License, Version 1.0
################################################################

# Qwt build configuration:
#
# The QWT_CONFIG list selects the components to build and can be set
# during configuration, for example:
#
#   cmake -DQWT_CONFIG="QwtDll;QwtPlot;QwtWidgets;QwtExamples" ...
#
# Supported switches:
#   QwtDll, QwtPlot, QwtPolar, QwtWidgets, QwtSvg, QwtOpenGL,
#   QwtDesigner, QwtDesignerSelfContained,
#   QwtExamples, QwtPlayground, QwtTests, QwtPkgConfig
#
# Documentation and man page generation are enabled with the cache variables:
#
#   cmake -DQWT_ENABLE_DOCS=ON -DQWT_ENABLE_MANPAGES=ON ...
#
# macOS framework builds are enabled with the cache variable:
#
#   cmake -DQWT_BUILD_MACOS_FRAMEWORK=ON ...

include(GNUInstallDirs)

option(QWT_ENABLE_DOCS "Generate Qwt HTML documentation with Doxygen" OFF)
option(QWT_ENABLE_MANPAGES "Generate Qwt man pages with Doxygen" OFF)
option(QWT_BUILD_MACOS_FRAMEWORK "Build Qwt as a macOS framework" OFF)

# Keep the previous default installation prefix.
if(CMAKE_INSTALL_PREFIX_INITIALIZED_TO_DEFAULT)
    if(WIN32)
        set(_qwt_default_prefix "C:/Qwt-${PROJECT_VERSION}-dev")
    else()
        set(_qwt_default_prefix "/usr/local/qwt-${PROJECT_VERSION}-dev")
    endif()
    set(CMAKE_INSTALL_PREFIX "${_qwt_default_prefix}"
        CACHE PATH "Installation prefix for Qwt" FORCE)
endif()

# Qt >= 5.6 (Qt 6 is supported as well).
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
    message(FATAL_ERROR "Qwt requires Qt >= 5.6 (found: ${QWT_QT_VERSION})")
endif()

# Qt 6 requires C++17; Qt 5 continues to use C++11.
if(QT_VERSION_MAJOR GREATER_EQUAL 6)
    set(CMAKE_CXX_STANDARD 17)
endif()

# Default configuration.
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

    set(QWT_CONFIG "${_qwt_default_config}" CACHE STRING
        "Enabled Qwt components")
endif()

# Accept spaces, semicolons and commas as separators.
string(REPLACE " " ";" _qwt_config_list "${QWT_CONFIG}")
string(REPLACE "," ";" _qwt_config_list "${_qwt_config_list}")
list(REMOVE_ITEM _qwt_config_list "")
list(REMOVE_DUPLICATES _qwt_config_list)

# Honor environment variables for disabling individual components.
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
    set(QWT_LIBRARY_TYPE SHARED)
else()
    set(QWT_BUILD_SHARED OFF)
    set(QWT_LIBRARY_TYPE STATIC)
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
        "QwtPolar requires QwtPlot; disabling QwtPolar.")
    set(QWT_ENABLE_POLAR OFF)
endif()

# Only load optional Qt modules when they are enabled in QWT_CONFIG.
set(QWT_ENABLE_SVG OFF)
if("QwtSvg" IN_LIST _qwt_config_list)
    find_package(Qt${QT_VERSION_MAJOR} QUIET COMPONENTS Svg)
    if(TARGET Qt${QT_VERSION_MAJOR}::Svg)
        set(QWT_ENABLE_SVG ON)
    else()
        message(WARNING
            "QwtSvg is enabled, but Qt was built without SVG support; "
            "disabling QwtSvg.")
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
            "QwtOpenGL is enabled, but Qt was built without OpenGL "
            "support; disabling QwtOpenGL.")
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
            "QwtDesigner is enabled, but Qt was built without Designer "
            "support; disabling QwtDesigner.")
    endif()
endif()

set(QWT_ENABLE_DESIGNER_SELF_CONTAINED OFF)
if(QWT_ENABLE_DESIGNER AND QWT_BUILD_SHARED AND
   "QwtDesignerSelfContained" IN_LIST _qwt_config_list)
    set(QWT_ENABLE_DESIGNER_SELF_CONTAINED ON)
endif()

set(QWT_ENABLE_MACOS_FRAMEWORK OFF)
if(QWT_BUILD_MACOS_FRAMEWORK)
    if(NOT APPLE)
        message(WARNING
            "QWT_BUILD_MACOS_FRAMEWORK is only supported on macOS; "
            "disabling macOS framework build.")
    elseif(NOT QWT_BUILD_SHARED)
        message(WARNING
            "QWT_BUILD_MACOS_FRAMEWORK requires a shared Qwt library; "
            "disabling macOS framework build.")
    else()
        set(QWT_ENABLE_MACOS_FRAMEWORK ON)
    endif()
endif()

# Common Qt libraries for the library and the Designer plugin.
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
