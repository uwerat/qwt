################################################################
# Qwt Widget Library
# Copyright (C) 1997   Josef Wilgen
# Copyright (C) 2002   Uwe Rathmann
#
# This library is free software; you can redistribute it and/or
# modify it under the terms of the Qwt License, Version 1.0
################################################################

# Qwt library (shared or static).

include(GenerateExportHeader)

if(QWT_BUILD_SHARED)
    add_library(qwt SHARED ${QWT_SOURCES} ${QWT_HEADERS})
else()
    add_library(qwt STATIC ${QWT_SOURCES} ${QWT_HEADERS})
endif()

add_library(Qwt::Qwt ALIAS qwt)

generate_export_header(qwt)
set(_qwt_export_header "${CMAKE_CURRENT_BINARY_DIR}/qwt_export.h")

set_target_properties(qwt PROPERTIES
    OUTPUT_NAME qwt
    EXPORT_NAME Qwt
    VERSION "${PROJECT_VERSION}"
    # The SONAME is incremented with every minor version.
    SOVERSION "${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}"
    POSITION_INDEPENDENT_CODE ON
)

if(QWT_ENABLE_FRAMEWORK)
    set(_qwt_install_include
        "${CMAKE_INSTALL_LIBDIR}/qwt.framework/Headers")
else()
    set(_qwt_install_include "${CMAKE_INSTALL_INCLUDEDIR}")
endif()

target_include_directories(qwt PUBLIC
    "$<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/src>"
    "$<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}>"
    "$<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/classincludes>"
    "$<INSTALL_INTERFACE:${_qwt_install_include}>"
)

if(QWT_ENABLE_FRAMEWORK)
    # Class forwarding headers are additionally installed to include.
    target_include_directories(qwt PUBLIC
        "$<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>"
    )
endif()

target_link_libraries(qwt PUBLIC ${QWT_QT_LIBRARIES})

if(NOT QWT_ENABLE_SVG)
    target_compile_definitions(qwt PUBLIC QWT_NO_SVG)
endif()

if(NOT QWT_ENABLE_OPENGL)
    target_compile_definitions(qwt PUBLIC QWT_NO_OPENGL)
endif()

if(QWT_ENABLE_FRAMEWORK)
    set_target_properties(qwt PROPERTIES
        FRAMEWORK TRUE
        FRAMEWORK_VERSION
            "${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}"
        MACOSX_FRAMEWORK_IDENTIFIER "org.qwt.Qwt"
        PUBLIC_HEADER "${QWT_HEADERS};${_qwt_export_header}"
    )
endif()

install(TARGETS qwt
    EXPORT QwtTargets
    RUNTIME DESTINATION "${CMAKE_INSTALL_LIBDIR}"
    LIBRARY DESTINATION "${CMAKE_INSTALL_LIBDIR}"
    ARCHIVE DESTINATION "${CMAKE_INSTALL_LIBDIR}"
    FRAMEWORK DESTINATION "${CMAKE_INSTALL_LIBDIR}"
)

if(NOT QWT_ENABLE_FRAMEWORK)
    install(FILES ${QWT_HEADERS} "${_qwt_export_header}"
        DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}"
    )
endif()

install(EXPORT QwtTargets
    FILE QwtTargets.cmake
    NAMESPACE Qwt::
    DESTINATION "${CMAKE_INSTALL_LIBDIR}/cmake/Qwt"
)
