################################################################
# Qwt Widget Library
# Copyright (C) The authors
#
# This library is free software; you can redistribute it and/or
# modify it under the terms of the Qwt License, Version 1.0
################################################################

cmake_minimum_required(VERSION 3.16)

include(cmake/QwtSetup.cmake)
include(cmake/QwtBuildFlags.cmake)
include(cmake/QwtTargets.cmake)
include(cmake/QwtPackaging.cmake)
include(cmake/QwtArchives.cmake)

macro(qwt_setup_version)

    file(STRINGS "${CMAKE_CURRENT_LIST_DIR}/src/qwt_global.h" _qwt_version_line
        REGEX "^#define[ \t]+QWT_VERSION_STR[ \t]+\"[0-9]+\\.[0-9]+\\.[0-9]+\""
        LIMIT_COUNT 1
    )

    string(REGEX REPLACE ".*\"([^\"]+)\".*" "\\1"
        QWT_VERSION "${_qwt_version_line}")

    set(QWT_VERSION_STRING "${QWT_VERSION}")

    set(QWT_VERSION_SUFFIX "" CACHE STRING
        "Suffix for Qwt install prefix and archive names (empty, -rcN or -dev)")
endmacro()

macro(qwt_setup_options)

    include(CMakeDependentOption)

    # Build in Release mode by default for single-configuration generators.
    # Multi-configuration generators select the configuration at build time.
    if(NOT CMAKE_CONFIGURATION_TYPES)
        if(NOT CMAKE_BUILD_TYPE)
            set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
        endif()

        if(CMAKE_BUILD_TYPE)
            set_property(CACHE CMAKE_BUILD_TYPE PROPERTY
                STRINGS Debug Release RelWithDebInfo MinSizeRel)
        endif()
    endif()

    if(UNIX)
        set(_qwt_pkgconfig_default ON)
    else()
        set(_qwt_pkgconfig_default OFF)
    endif()

    if(WIN32)
        set(_qwt_designer_self_contained_default ON)
    else()
        set(_qwt_designer_self_contained_default OFF)
    endif()

    option(QWT_ENABLE_LIBRARY "Build the Qwt library" ON)
    option(QWT_ENABLE_PLOT "Build QwtPlot" ON)
    cmake_dependent_option(QWT_ENABLE_POLAR
        "Build QwtPolar"
        ON "QWT_ENABLE_PLOT" OFF)
    option(QWT_ENABLE_CONTROLS "Build Qwt controls" ON)
    option(QWT_ENABLE_SVG "Enable SVG support when available in Qt" ON)
    option(QWT_ENABLE_OPENGL "Enable OpenGL support when available in Qt" ON)
    option(QWT_ENABLE_DESIGNER "Build the Qt Designer plugin when available" ON)
    cmake_dependent_option(QWT_ENABLE_DESIGNER_SELF_CONTAINED
        "Compile Qwt sources into the Designer plugin"
        ${_qwt_designer_self_contained_default}
        "QWT_ENABLE_LIBRARY" ON)
    cmake_dependent_option(QWT_ENABLE_EXAMPLES
        "Build Qwt examples and playground applications"
        OFF "QWT_ENABLE_LIBRARY" OFF)
    cmake_dependent_option(QWT_ENABLE_TESTS
        "Build Qwt tests"
        OFF "QWT_ENABLE_LIBRARY" OFF)
    option(QWT_INSTALL_DOC_HTML "Install HTML documentation" ON)
    option(QWT_INSTALL_DOC_MAN "Install man pages" OFF)
    cmake_dependent_option(QWT_ENABLE_PKGCONFIG
        "Generate and install a pkg-config file"
        ${_qwt_pkgconfig_default}
        "QWT_ENABLE_LIBRARY" OFF)
    cmake_dependent_option(QWT_ENABLE_QMAKE_FEATURE
        "Generate the qmake feature file"
        ON "QWT_ENABLE_LIBRARY" OFF)
    option(QWT_ENABLE_ASAN "Build with AddressSanitizer support" OFF)
    option(QWT_ENABLE_UBSAN
        "Build with UndefinedBehaviorSanitizer support" OFF)
    option(QWT_BUILD_MACOS_FRAMEWORK "Build Qwt as a macOS framework" OFF)
    unset(_qwt_pkgconfig_default)
    unset(_qwt_designer_self_contained_default)

    # Effective feature flags for the build. qwt_setup_qt() clears a flag when
    # the requested module is unavailable in the detected Qt installation.
    set(QWT_HAVE_SVG ${QWT_ENABLE_SVG})
    set(QWT_HAVE_OPENGL ${QWT_ENABLE_OPENGL})
    set(QWT_HAVE_DESIGNER ${QWT_ENABLE_DESIGNER})

    # Keep the previous default installation prefix.
    if(CMAKE_INSTALL_PREFIX_INITIALIZED_TO_DEFAULT)
        if(WIN32)
            set(_qwt_default_prefix
                "C:/Qwt-${QWT_VERSION_STRING}${QWT_VERSION_SUFFIX}")
        else()
            set(_qwt_default_prefix
                "/usr/local/qwt-${QWT_VERSION_STRING}${QWT_VERSION_SUFFIX}")
        endif()
        set(CMAKE_INSTALL_PREFIX "${_qwt_default_prefix}"
            CACHE PATH "Installation prefix for Qwt" FORCE)
    endif()

    include(GNUInstallDirs)

    set(QWT_ENABLE_MACOS_FRAMEWORK OFF)
    if(QWT_BUILD_MACOS_FRAMEWORK)
        if(NOT APPLE)
            message(WARNING
                "QWT_BUILD_MACOS_FRAMEWORK is only supported on macOS; "
                "disabling macOS framework build.")
        elseif(NOT BUILD_SHARED_LIBS)
            message(WARNING
                "QWT_BUILD_MACOS_FRAMEWORK requires a shared Qwt library; "
                "disabling macOS framework build.")
        else()
            set(QWT_ENABLE_MACOS_FRAMEWORK ON)
        endif()
    endif()
endmacro()

################################################################
# Qwt
################################################################

qwt_setup_version()

project(Qwt
    VERSION ${QWT_VERSION}
    LANGUAGES CXX
    HOMEPAGE_URL "https://github.com/uwerat/qwt")

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC OFF)
set(CMAKE_AUTORCC ON)

qwt_setup_options()

if(QWT_ENABLE_LIBRARY OR
   (QWT_ENABLE_DESIGNER AND QWT_ENABLE_DESIGNER_SELF_CONTAINED))
    qwt_setup_qt()
    qwt_apply_build_flags()
    qwt_apply_sanitizer_flags()
endif()

include(src/sources.cmake)
include(cmake/QwtClassIncludes.cmake)

qwt_generate_export_header(QWT_EXPORT_HEADER)

qwt_generate_class_includes(QWT_CLASS_HEADERS
    HEADERS ${QWT_HEADERS}
    OUTPUT_DIR "${PROJECT_BINARY_DIR}/classincludes"
)

qwt_generate_class_includes(QWT_SOURCE_ARCHIVE_CLASS_HEADERS
    HEADERS ${QWT_SOURCE_ARCHIVE_HEADERS}
    OUTPUT_DIR "${PROJECT_BINARY_DIR}/source_archive_classincludes"
)

if(QWT_ENABLE_LIBRARY)
    add_subdirectory(src)
endif()

if(QWT_HAVE_DESIGNER)
    add_subdirectory(designer)
endif()

if(QWT_ENABLE_EXAMPLES)
    add_subdirectory(examples)
    add_subdirectory(playground)
endif()

if(QWT_ENABLE_TESTS)
    add_subdirectory(tests)
endif()

add_subdirectory(doc)

qwt_add_source_archive()

if(TARGET doc)
    qwt_add_release_archive()
endif()

######################################################################
# Installation
######################################################################

if(QWT_ENABLE_LIBRARY)
    # Install class forwarding headers directly into the include directory.
    # macOS framework builds install them as part of the framework bundle instead.
    if(NOT QWT_ENABLE_MACOS_FRAMEWORK)
        install(FILES ${QWT_CLASS_HEADERS}
            DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}"
        )
    endif()

    # Install the CMake package configuration for find_package(Qwt).
    qwt_generate_cmake_config(QWT_CMAKE_CONFIG_FILES)
    install(FILES ${QWT_CMAKE_CONFIG_FILES}
        DESTINATION "${CMAKE_INSTALL_LIBDIR}/cmake/Qwt"
    )

    if(QWT_ENABLE_PKGCONFIG)
        qwt_generate_pkg_config(QWT_PKGCONFIG_FILE)
        install(FILES "${QWT_PKGCONFIG_FILE}"
            DESTINATION "${CMAKE_INSTALL_LIBDIR}/pkgconfig"
        )
    endif()

    if(QWT_ENABLE_QMAKE_FEATURE)
        qwt_generate_qmake_prf(QWT_PRF_FILE)
        install(FILES "${QWT_PRF_FILE}"
            DESTINATION "features"
        )
    endif()
endif()

if(QWT_INSTALL_DOC_HTML)

    # Install pre-generated documentation from the source tree as fallback and
    # generated documentation from the build tree when it has been built.

    if(EXISTS "${PROJECT_SOURCE_DIR}/doc/html")
        install(DIRECTORY "${PROJECT_SOURCE_DIR}/doc/html"
            DESTINATION doc
        )
    endif()

    install(DIRECTORY "${CMAKE_BINARY_DIR}/doc/html"
        DESTINATION doc
        OPTIONAL
    )
endif()

if(UNIX AND QWT_INSTALL_DOC_MAN)
    if(EXISTS "${PROJECT_SOURCE_DIR}/doc/man")
        install(DIRECTORY "${PROJECT_SOURCE_DIR}/doc/man"
            DESTINATION doc
        )
    endif()

    install(DIRECTORY "${CMAKE_BINARY_DIR}/doc/man"
        DESTINATION doc
        OPTIONAL
    )
endif()
