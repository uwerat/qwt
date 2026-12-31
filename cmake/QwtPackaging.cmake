################################################################
# Qwt Widget Library
# Copyright (C) The authors
#
# This library is free software; you can redistribute it and/or
# modify it under the terms of the Qwt License, Version 1.0
################################################################

include(CMakePackageConfigHelpers)

# Generate the CMake package configuration files for find_package(Qwt).
function(qwt_generate_cmake_config output_var)
    set(_config_file "${CMAKE_BINARY_DIR}/QwtConfig.cmake")
    set(_version_file "${CMAKE_BINARY_DIR}/QwtConfigVersion.cmake")

    configure_package_config_file(
        "${PROJECT_SOURCE_DIR}/cmake/QwtConfig.cmake.in"
        "${_config_file}"
        INSTALL_DESTINATION "${CMAKE_INSTALL_LIBDIR}/cmake/Qwt"
    )

    write_basic_package_version_file(
        "${_version_file}"
        VERSION "${PROJECT_VERSION}"
        COMPATIBILITY SameMajorVersion
    )

    set(${output_var}
        "${_config_file}"
        "${_version_file}"
        PARENT_SCOPE
    )
endfunction()

# Generate the pkg-config file (Qt<qt-major>Qwt<qwt-major>.pc).
function(qwt_generate_pkg_config output_file)
    if(IS_ABSOLUTE "${CMAKE_INSTALL_LIBDIR}")
        set(_libdir "${CMAKE_INSTALL_LIBDIR}")
    else()
        set(_libdir "\${prefix}/${CMAKE_INSTALL_LIBDIR}")
    endif()

    if(QWT_ENABLE_MACOS_FRAMEWORK)
        set(_includedir "\${libdir}/qwt.framework/Headers")
        set(_libs "-F\${libdir} -framework qwt")
        set(_cflags "-F\${libdir} -I\${includedir}")
    else()
        if(IS_ABSOLUTE "${CMAKE_INSTALL_INCLUDEDIR}")
            set(_includedir "${CMAKE_INSTALL_INCLUDEDIR}")
        else()
            set(_includedir
                "\${prefix}/${CMAKE_INSTALL_INCLUDEDIR}")
        endif()

        set(_libs "-L\${libdir} -lqwt")
        set(_cflags "-I\${includedir}")
    endif()

    set(QWT_PKGCONFIG_LIBDIR "${_libdir}")
    set(QWT_PKGCONFIG_INCLUDEDIR "${_includedir}")
    set(QWT_PKGCONFIG_LIBS "${_libs}")
    set(QWT_PKGCONFIG_CFLAGS "${_cflags}")

    string(REPLACE ";" " " QWT_PKGCONFIG_REQUIRES
        "${QWT_PKGCONFIG_REQUIRES}")

    file(MAKE_DIRECTORY "${CMAKE_BINARY_DIR}/lib/pkgconfig")

    set(_file
        "${CMAKE_BINARY_DIR}/lib/pkgconfig/Qt${QT_VERSION_MAJOR}Qwt${PROJECT_VERSION_MAJOR}.pc")

    configure_file(
        "${PROJECT_SOURCE_DIR}/cmake/Qwt.pc.in"
        "${_file}"
        @ONLY
    )

    set(${output_file} "${_file}" PARENT_SCOPE)
endfunction()

# Generate the qmake feature file (qwt.prf).
function(qwt_generate_qmake_prf output_file)
    set(_qt_modules
        widgets
        printsupport
        concurrent
    )

    if(QWT_ENABLE_SVG)
        list(APPEND _qt_modules svg)
    endif()

    if(QWT_ENABLE_OPENGL)
        list(APPEND _qt_modules opengl)
        if(QT_VERSION_MAJOR GREATER_EQUAL 6)
            list(APPEND _qt_modules openglwidgets)
        endif()
    endif()

    string(REPLACE ";" " " QWT_PRF_QT_MODULES "${_qt_modules}")

    set(_defines)
    if(NOT BUILD_SHARED_LIBS)
        list(APPEND _defines QWT_STATIC_DEFINE)
    endif()
    if(NOT QWT_ENABLE_SVG)
        list(APPEND _defines QWT_NO_SVG)
    endif()
    if(NOT QWT_ENABLE_OPENGL)
        list(APPEND _defines QWT_NO_OPENGL)
    endif()

    set(QWT_PRF_DEFINES_LINE)
    if(_defines)
        string(REPLACE ";" " " _defines "${_defines}")
        set(QWT_PRF_DEFINES_LINE "DEFINES *= ${_defines}")
    endif()

    if(QWT_ENABLE_MACOS_FRAMEWORK)
        set(QWT_PRF_INCLUDEPATH
            "${CMAKE_INSTALL_FULL_LIBDIR}/qwt.framework/Headers")
        set(QWT_PRF_LIBS
            "-F${CMAKE_INSTALL_FULL_LIBDIR} -framework qwt")
    else()
        set(QWT_PRF_INCLUDEPATH "${CMAKE_INSTALL_FULL_INCLUDEDIR}")
        set(QWT_PRF_LIBS
            "-L${CMAKE_INSTALL_FULL_LIBDIR} -lqwt")
    endif()

    file(MAKE_DIRECTORY "${CMAKE_BINARY_DIR}/features")

    set(_file "${CMAKE_BINARY_DIR}/features/qwt.prf")

    configure_file(
        "${PROJECT_SOURCE_DIR}/cmake/qwt.prf.in"
        "${_file}"
        @ONLY
    )

    set(${output_file} "${_file}" PARENT_SCOPE)
endfunction()
