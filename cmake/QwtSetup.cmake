################################################################
# Qwt Widget Library
# Copyright (C) The authors
#
# This library is free software; you can redistribute it and/or
# modify it under the terms of the Qwt License, Version 1.0
################################################################

function(qwt_setup_qt)
    find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Core)
    find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS
        Core
        Gui
        Widgets
        PrintSupport
        Concurrent
    )

    if(DEFINED QT_VERSION)
        set(_qwt_qt_version "${QT_VERSION}")
    else()
        set(_qwt_qt_version "${Qt${QT_VERSION_MAJOR}Core_VERSION}")
    endif()

    if(_qwt_qt_version VERSION_LESS "5.6.0")
        message(FATAL_ERROR
            "Qwt requires Qt >= 5.6 (found: ${_qwt_qt_version})")
    endif()

    set(_qwt_qt_libraries
        Qt${QT_VERSION_MAJOR}::Widgets
        Qt${QT_VERSION_MAJOR}::PrintSupport
        Qt${QT_VERSION_MAJOR}::Concurrent
    )
    set(_qwt_qt_dependency_components
        Core
        Gui
        Widgets
        PrintSupport
        Concurrent
    )
    set(_qwt_pkgconfig_requires
        "Qt${QT_VERSION_MAJOR}Widgets"
        "Qt${QT_VERSION_MAJOR}Concurrent"
        "Qt${QT_VERSION_MAJOR}PrintSupport"
    )

    if(QWT_ENABLE_SVG)
        find_package(Qt${QT_VERSION_MAJOR} QUIET COMPONENTS Svg)
        if(TARGET Qt${QT_VERSION_MAJOR}::Svg)
            list(APPEND _qwt_qt_libraries Qt${QT_VERSION_MAJOR}::Svg)
            list(APPEND _qwt_qt_dependency_components Svg)
            list(APPEND _qwt_pkgconfig_requires
                "Qt${QT_VERSION_MAJOR}Svg")
        else()
            message(FATAL_ERROR
                "QwtSvg is enabled (QWT_ENABLE_SVG=ON), but Qt was built "
                "without SVG support. Disable QWT_ENABLE_SVG or use a Qt "
                "installation with the Svg module.")
        endif()
    endif()

    if(QWT_ENABLE_OPENGL)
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
            list(APPEND _qwt_qt_libraries
                Qt${QT_VERSION_MAJOR}::OpenGL)
            list(APPEND _qwt_qt_dependency_components OpenGL)
            list(APPEND _qwt_pkgconfig_requires
                "Qt${QT_VERSION_MAJOR}OpenGL")

            if(QT_VERSION_MAJOR GREATER_EQUAL 6)
                list(APPEND _qwt_qt_libraries
                    Qt${QT_VERSION_MAJOR}::OpenGLWidgets)
                list(APPEND _qwt_qt_dependency_components OpenGLWidgets)
                list(APPEND _qwt_pkgconfig_requires
                    "Qt${QT_VERSION_MAJOR}OpenGLWidgets")
            endif()
        else()
            message(FATAL_ERROR
                "QwtOpenGL is enabled (QWT_ENABLE_OPENGL=ON), but Qt was "
                "built without OpenGL support. Disable QWT_ENABLE_OPENGL or "
                "use a Qt installation with the OpenGL module.")
        endif()
    endif()

    set(QWT_HAVE_DESIGNER OFF)
    if(QWT_ENABLE_DESIGNER)
        find_package(Qt${QT_VERSION_MAJOR} QUIET COMPONENTS
            Designer UiPlugin)
        if(TARGET Qt${QT_VERSION_MAJOR}::Designer AND
           TARGET Qt${QT_VERSION_MAJOR}::UiPlugin)
            set(QWT_HAVE_DESIGNER ON)
        else()
            message(WARNING
                "QwtDesigner is enabled, but Qt was built without Designer "
                "support; disabling QwtDesigner for this configuration.")
        endif()
    endif()

    set(QT_VERSION_MAJOR "${QT_VERSION_MAJOR}" PARENT_SCOPE)
    set(QWT_HAVE_DESIGNER "${QWT_HAVE_DESIGNER}" PARENT_SCOPE)
    set(QWT_QT_LIBRARIES "${_qwt_qt_libraries}" PARENT_SCOPE)
    set(QWT_QT_DEPENDENCY_COMPONENTS
        "${_qwt_qt_dependency_components}" PARENT_SCOPE)
    set(QWT_PKGCONFIG_REQUIRES "${_qwt_pkgconfig_requires}" PARENT_SCOPE)
endfunction()
