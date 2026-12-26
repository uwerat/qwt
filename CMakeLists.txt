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

# Optional AddressSanitizer instrumentation for all targets.
option(QWT_ENABLE_ASAN "Build with AddressSanitizer support" OFF)

if(QWT_ENABLE_ASAN)
    include(CheckCXXCompilerFlag)

    if(MSVC)
        set(_qwt_asan_flag "/fsanitize=address")
        set(_qwt_asan_compile_options "/fsanitize=address")
    elseif(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        set(_qwt_asan_flag "-fsanitize=address")
        set(_qwt_asan_compile_options
            "-fsanitize=address"
            "-fno-omit-frame-pointer"
        )
    else()
        message(FATAL_ERROR
            "QWT_ENABLE_ASAN is not supported by "
            "${CMAKE_CXX_COMPILER_ID}.")
    endif()

    # The sanitizer flag has to be passed to the linker as well.
    set(_qwt_asan_saved_link_options "${CMAKE_REQUIRED_LINK_OPTIONS}")
    set(CMAKE_REQUIRED_LINK_OPTIONS "${_qwt_asan_flag}")
    check_cxx_compiler_flag("${_qwt_asan_flag}" QWT_HAVE_ASAN)
    set(CMAKE_REQUIRED_LINK_OPTIONS "${_qwt_asan_saved_link_options}")
    unset(_qwt_asan_saved_link_options)

    if(NOT QWT_HAVE_ASAN)
        message(FATAL_ERROR
            "AddressSanitizer is not supported by "
            "${CMAKE_CXX_COMPILER_ID} (flag: ${_qwt_asan_flag}).")
    endif()

    add_compile_options(${_qwt_asan_compile_options})
    add_link_options("${_qwt_asan_flag}")
endif()

# Optional UndefinedBehaviorSanitizer instrumentation for all targets.
option(QWT_ENABLE_UBSAN
    "Build with UndefinedBehaviorSanitizer support" OFF)

if(QWT_ENABLE_UBSAN)
    include(CheckCXXCompilerFlag)

    if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        set(_qwt_ubsan_flag "-fsanitize=undefined")
        set(_qwt_ubsan_compile_options
            "-fsanitize=undefined"
            "-fno-sanitize-recover=all"
        )
    else()
        message(FATAL_ERROR
            "QWT_ENABLE_UBSAN is not supported by "
            "${CMAKE_CXX_COMPILER_ID}.")
    endif()

    # The sanitizer flag has to be passed to the linker as well.
    set(_qwt_ubsan_saved_link_options "${CMAKE_REQUIRED_LINK_OPTIONS}")
    set(CMAKE_REQUIRED_LINK_OPTIONS "${_qwt_ubsan_flag}")
    check_cxx_compiler_flag("${_qwt_ubsan_flag}" QWT_HAVE_UBSAN)
    set(CMAKE_REQUIRED_LINK_OPTIONS "${_qwt_ubsan_saved_link_options}")
    unset(_qwt_ubsan_saved_link_options)

    if(NOT QWT_HAVE_UBSAN)
        message(FATAL_ERROR
            "UndefinedBehaviorSanitizer is not supported by "
            "${CMAKE_CXX_COMPILER_ID} (flag: ${_qwt_ubsan_flag}).")
    endif()

    add_compile_options(${_qwt_ubsan_compile_options})
    add_link_options("${_qwt_ubsan_flag}")
endif()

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

if(QWT_ENABLE_DOCS OR QWT_ENABLE_MANPAGES)
    add_subdirectory(doc)
endif()

######################################################################
# Installation
######################################################################

include(CMakePackageConfigHelpers)

# Install class forwarding headers directly into the include directory.
# macOS framework builds install them as part of the framework bundle instead.
if(NOT QWT_ENABLE_MACOS_FRAMEWORK)
    install(FILES ${QWT_CLASS_HEADERS}
        DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}"
    )
endif()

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

    if(QWT_ENABLE_MACOS_FRAMEWORK)
        set(QWT_PKGCONFIG_INCLUDEDIR
            "\${libdir}/qwt.framework/Headers")
        set(QWT_PKGCONFIG_LIBS "-F\${libdir} -framework qwt")
        set(QWT_PKGCONFIG_CFLAGS "-F\${libdir} -I\${includedir}")
    else()
        if(IS_ABSOLUTE "${CMAKE_INSTALL_INCLUDEDIR}")
            set(QWT_PKGCONFIG_INCLUDEDIR "${CMAKE_INSTALL_INCLUDEDIR}")
        else()
            set(QWT_PKGCONFIG_INCLUDEDIR
                "\${prefix}/${CMAKE_INSTALL_INCLUDEDIR}")
        endif()

        set(QWT_PKGCONFIG_LIBS "-L\${libdir} -lqwt")
        set(QWT_PKGCONFIG_CFLAGS "-I\${includedir}")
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

# Generate the qmake feature file (qwt.prf).
set(QWT_PRF_QT_MODULES
    widgets
    printsupport
    concurrent
)

if(QWT_ENABLE_SVG)
    list(APPEND QWT_PRF_QT_MODULES svg)
endif()

if(QWT_ENABLE_OPENGL)
    list(APPEND QWT_PRF_QT_MODULES opengl)
    if(QT_VERSION_MAJOR GREATER_EQUAL 6)
        list(APPEND QWT_PRF_QT_MODULES openglwidgets)
    endif()
endif()

string(REPLACE ";" " " QWT_PRF_QT_MODULES "${QWT_PRF_QT_MODULES}")

set(_qwt_prf_defines)
if(NOT QWT_BUILD_SHARED)
    list(APPEND _qwt_prf_defines QWT_STATIC_DEFINE)
endif()
if(NOT QWT_ENABLE_SVG)
    list(APPEND _qwt_prf_defines QWT_NO_SVG)
endif()
if(NOT QWT_ENABLE_OPENGL)
    list(APPEND _qwt_prf_defines QWT_NO_OPENGL)
endif()

set(QWT_PRF_DEFINES_LINE)
if(_qwt_prf_defines)
    string(REPLACE ";" " " _qwt_prf_defines "${_qwt_prf_defines}")
    set(QWT_PRF_DEFINES_LINE "DEFINES *= ${_qwt_prf_defines}")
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
set(QWT_PRF_FILE "${CMAKE_BINARY_DIR}/features/qwt.prf")

configure_file(
    "${PROJECT_SOURCE_DIR}/cmake/qwt.prf.in"
    "${QWT_PRF_FILE}"
    @ONLY
)

install(FILES "${QWT_PRF_FILE}"
    DESTINATION "features"
)

# Install generated HTML documentation when QWT_ENABLE_DOCS is enabled.
# Otherwise install pre-generated documentation from the source tree if present.
if(QWT_ENABLE_DOCS)
    install(DIRECTORY "${CMAKE_BINARY_DIR}/doc/html"
        DESTINATION doc
    )
elseif(EXISTS "${PROJECT_SOURCE_DIR}/doc/html")
    install(DIRECTORY "${PROJECT_SOURCE_DIR}/doc/html"
        DESTINATION doc
    )
endif()

# Man pages are generated independently with QWT_ENABLE_MANPAGES.
if(UNIX)
    if(QWT_ENABLE_MANPAGES)
        install(DIRECTORY "${CMAKE_BINARY_DIR}/doc/man"
            DESTINATION doc
        )
    elseif(EXISTS "${PROJECT_SOURCE_DIR}/doc/man")
        install(DIRECTORY "${PROJECT_SOURCE_DIR}/doc/man"
            DESTINATION doc
        )
    endif()
endif()
