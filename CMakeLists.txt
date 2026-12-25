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

# Qt >= 5.6 and C++11 are the minimum requirements;
# Qt 6 switches to C++17 (see cmake/QwtOptions.cmake).
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Hide symbols by default; public symbols are exported with QWT_EXPORT.
set(CMAKE_CXX_VISIBILITY_PRESET hidden CACHE STRING
    "Default symbol visibility for C++ targets")

# Build in Release mode by default.
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
    set_property(CACHE CMAKE_BUILD_TYPE PROPERTY
        STRINGS Debug Release RelWithDebInfo MinSizeRel)
endif()

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC OFF)
set(CMAKE_AUTORCC ON)

# Disable Qt keywords.
add_compile_definitions(QT_NO_KEYWORDS)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    # Enable warnings.
    add_compile_options(-Wall -Wextra)

    if(CMAKE_SYSTEM_NAME STREQUAL "Linux")
        include(CheckCXXCompilerFlag)
        check_cxx_compiler_flag(-Wsuggest-override
            QWT_HAVE_SUGGEST_OVERRIDE)
        if(QWT_HAVE_SUGGEST_OVERRIDE)
            add_compile_options(-Wsuggest-override)
        endif()

        # Linux optimization options.
        add_compile_options(-fno-math-errno -funsafe-math-optimizations)
    endif()
endif()

include(cmake/QwtOptions.cmake)
include(src/QwtSources.cmake)
include(classincludes/QwtClassIncludes.cmake)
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

# Install class forwarding headers directly into the include directory.
install(FILES ${QWT_CLASS_HEADERS}
    DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}"
)

# Install the CMake package configuration for find_package(Qwt).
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

# Generate the pkg-config file (Qt5Qwt6.pc or Qt6Qwt6.pc).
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

# Only install documentation if it has been generated (e.g. by Doxygen).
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
