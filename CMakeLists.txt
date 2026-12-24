################################################################
# Qwt Widget Library
# Copyright (C) 1997   Josef Wilgen
# Copyright (C) 2002   Uwe Rathmann
#
# This library is free software; you can redistribute it and/or
# modify it under the terms of the Qwt License, Version 1.0
################################################################

cmake_minimum_required(VERSION 3.16)

project(Qwt VERSION 6.4.0 LANGUAGES CXX)

# Qt >= 5.6 und C++11 sind die Mindestanforderungen;
# für Qt 6 wird auf C++17 umgeschaltet (siehe cmake/QwtOptions.cmake).
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Wie in qwtbuild.pri standardmäßig im Release-Modus bauen.
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build-Typ" FORCE)
    set_property(CACHE CMAKE_BUILD_TYPE PROPERTY
        STRINGS Debug Release RelWithDebInfo MinSizeRel)
endif()

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

# qwtbuild.pri verwendet CONFIG += no_keywords.
add_compile_definitions(QT_NO_KEYWORDS)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    # Entspricht CONFIG += warn_on aus qwtbuild.pri.
    add_compile_options(-Wall -Wextra)

    if(CMAKE_SYSTEM_NAME STREQUAL "Linux")
        include(CheckCXXCompilerFlag)
        check_cxx_compiler_flag(-Wsuggest-override
            QWT_HAVE_SUGGEST_OVERRIDE)
        if(QWT_HAVE_SUGGEST_OVERRIDE)
            add_compile_options(-Wsuggest-override)
        endif()

        # Entspricht den Compileroptionen aus qwtbuild.pri.
        add_compile_options(-fno-math-errno -funsafe-math-optimizations)
    endif()
endif()

include(cmake/QwtOptions.cmake)
include(cmake/QwtSources.cmake)
include(cmake/QwtClassIncludes.cmake)
include(cmake/QwtHelpers.cmake)

add_subdirectory(src)

if(QWT_ENABLE_DESIGNER)
    add_subdirectory(designer)
endif()

if(QWT_ENABLE_EXAMPLES)
    add_subdirectory(examples)
endif()

if(QWT_ENABLE_PLAYGROUND)
    add_subdirectory(playground)
endif()

if(QWT_ENABLE_TESTS)
    add_subdirectory(tests)
endif()

######################################################################
# Installation
######################################################################

include(CMakePackageConfigHelpers)

# Klassenweiterleitungsheader landen wie bei qmake direkt im Include-Ordner.
install(FILES ${QWT_CLASS_HEADERS}
    DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}"
)

# CMake-Paketkonfiguration für find_package(Qwt) installieren.
set(QWT_CMAKE_INSTALL_DIR
    "${CMAKE_INSTALL_LIBDIR}/cmake/Qwt")

configure_package_config_file(
    "${PROJECT_SOURCE_DIR}/cmake/QwtConfig.cmake.in"
    "${CMAKE_BINARY_DIR}/QwtConfig.cmake"
    INSTALL_DESTINATION "${QWT_CMAKE_INSTALL_DIR}"
)

write_basic_package_version_file(
    "${CMAKE_BINARY_DIR}/QwtConfigVersion.cmake"
    VERSION "${PROJECT_VERSION}"
    COMPATIBILITY SameMajorVersion
)

install(FILES
    "${CMAKE_BINARY_DIR}/QwtConfig.cmake"
    "${CMAKE_BINARY_DIR}/QwtConfigVersion.cmake"
    DESTINATION "${QWT_CMAKE_INSTALL_DIR}"
)

# pkg-config-Datei (Qt5Qwt6.pc bzw. Qt6Qwt6.pc) erzeugen.
if(QWT_ENABLE_PKGCONFIG)
    if(IS_ABSOLUTE "${CMAKE_INSTALL_LIBDIR}")
        set(QWT_PKGCONFIG_LIBDIR "${CMAKE_INSTALL_LIBDIR}")
    else()
        set(QWT_PKGCONFIG_LIBDIR
            "\${prefix}/${CMAKE_INSTALL_LIBDIR}")
    endif()

    if(IS_ABSOLUTE "${CMAKE_INSTALL_INCLUDEDIR}")
        set(QWT_PKGCONFIG_INCLUDEDIR "${CMAKE_INSTALL_INCLUDEDIR}")
    else()
        set(QWT_PKGCONFIG_INCLUDEDIR
            "\${prefix}/${CMAKE_INSTALL_INCLUDEDIR}")
    endif()

    string(REPLACE ";" " " QWT_PKGCONFIG_REQUIRES
        "${QWT_PKGCONFIG_REQUIRES}")

    file(MAKE_DIRECTORY "${CMAKE_BINARY_DIR}/lib/pkgconfig")

    set(QWT_PKGCONFIG_FILE
        "${CMAKE_BINARY_DIR}/lib/pkgconfig/Qt${QT_VERSION_MAJOR}Qwt6.pc")

    configure_file(
        "${PROJECT_SOURCE_DIR}/cmake/Qwt6.pc.in"
        "${QWT_PKGCONFIG_FILE}"
        @ONLY
    )

    install(FILES "${QWT_PKGCONFIG_FILE}"
        DESTINATION "${CMAKE_INSTALL_LIBDIR}/pkgconfig"
    )
endif()

# Die bisherigen qmake-Features weiter mitinstallieren, solange die
# qmake-Dateien im Quellbaum vorhanden sind.
if(EXISTS "${PROJECT_SOURCE_DIR}/qwt.prf")
    install(FILES
        "${PROJECT_SOURCE_DIR}/qwtconfig.pri"
        "${PROJECT_SOURCE_DIR}/qwtfunctions.pri"
        "${PROJECT_SOURCE_DIR}/qwt.prf"
        DESTINATION features
    )
endif()

# Dokumentation nur installieren, wenn sie (z.B. durch Doxygen) erzeugt wurde.
if(EXISTS "${PROJECT_SOURCE_DIR}/doc/html")
    install(DIRECTORY "${PROJECT_SOURCE_DIR}/doc/html"
        DESTINATION doc
    )
endif()

if(UNIX AND EXISTS "${PROJECT_SOURCE_DIR}/doc/man")
    install(DIRECTORY "${PROJECT_SOURCE_DIR}/doc/man"
        DESTINATION doc
    )
endif()
