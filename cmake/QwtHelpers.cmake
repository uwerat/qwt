################################################################
# Qwt Widget Library
# Copyright (C) 1997   Josef Wilgen
# Copyright (C) 2002   Uwe Rathmann
#
# This library is free software; you can redistribute it and/or
# modify it under the terms of the Qwt License, Version 1.0
################################################################

include(GenerateExportHeader)

# Add the Qwt library (shared or static).
function(qwt_add_library target)
    cmake_parse_arguments(QWT_LIB "" ""
        "SOURCES;HEADERS;PRIVATE_HEADERS;LIBRARIES" ${ARGN})

    add_library(${target} ${QWT_LIBRARY_TYPE}
        ${QWT_LIB_SOURCES}
        ${QWT_LIB_HEADERS}
        ${QWT_LIB_PRIVATE_HEADERS}
    )
    add_library(Qwt::Qwt ALIAS ${target})
    target_link_libraries(${target} PUBLIC ${QWT_LIB_LIBRARIES})

    set_target_properties(${target} PROPERTIES
        OUTPUT_NAME qwt
        EXPORT_NAME Qwt
        VERSION "${PROJECT_VERSION}"
        # The SONAME is incremented with every minor version.
        SOVERSION "${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}"
        POSITION_INDEPENDENT_CODE ON
    )
endfunction()

# Generate the export header for a library target and return its path.
function(qwt_generate_export_header target export_header_var)
    generate_export_header(${target})

    set(_export_header "${CMAKE_CURRENT_BINARY_DIR}/${target}_export.h")
    set_source_files_properties("${_export_header}" PROPERTIES GENERATED TRUE)
    target_sources(${target} PRIVATE "${_export_header}")

    set(${export_header_var} "${_export_header}" PARENT_SCOPE)
endfunction()

# Install the Qwt library target, its public headers and CMake package export.
function(qwt_install_library target export_header)
    if(QWT_ENABLE_MACOS_FRAMEWORK)
        # macOS framework builds copy the generated headers into the bundle
        # only when they are listed as target sources.
        set_source_files_properties(${QWT_CLASS_HEADERS}
            PROPERTIES GENERATED TRUE)
        target_sources(${target} PRIVATE ${QWT_CLASS_HEADERS})

        target_include_directories(${target} PUBLIC
            "$<INSTALL_INTERFACE:${CMAKE_INSTALL_LIBDIR}/qwt.framework/Headers>"
        )

        set(_qwt_macos_framework_headers
            ${QWT_HEADERS}
            ${QWT_CLASS_HEADERS}
            ${export_header}
        )

        set_target_properties(${target} PROPERTIES
            FRAMEWORK TRUE
            FRAMEWORK_VERSION
                "${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}"
            MACOSX_FRAMEWORK_IDENTIFIER "org.qwt.Qwt"
            PUBLIC_HEADER "${_qwt_macos_framework_headers}"
        )
    else()
        target_include_directories(${target} PUBLIC
            "$<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>"
        )

        install(FILES ${QWT_HEADERS} "${export_header}"
            DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}"
        )
    endif()

    install(TARGETS ${target}
        EXPORT QwtTargets
        RUNTIME DESTINATION "${CMAKE_INSTALL_LIBDIR}"
        LIBRARY DESTINATION "${CMAKE_INSTALL_LIBDIR}"
        ARCHIVE DESTINATION "${CMAKE_INSTALL_LIBDIR}"
        FRAMEWORK DESTINATION "${CMAKE_INSTALL_LIBDIR}"
    )

    install(EXPORT QwtTargets
        FILE QwtTargets.cmake
        NAMESPACE Qwt::
        DESTINATION "${CMAKE_INSTALL_LIBDIR}/cmake/Qwt"
    )
endfunction()

# Add an example/playground/test application.
function(qwt_add_application target)
    cmake_parse_arguments(QWT_APP "" "" "SOURCES;HEADERS;RESOURCES;LIBRARIES"
        ${ARGN})

    set(_files)
    foreach(_file IN LISTS QWT_APP_SOURCES)
        list(APPEND _files "${CMAKE_CURRENT_SOURCE_DIR}/${_file}")
    endforeach()
    foreach(_file IN LISTS QWT_APP_HEADERS)
        list(APPEND _files "${CMAKE_CURRENT_SOURCE_DIR}/${_file}")
    endforeach()
    foreach(_file IN LISTS QWT_APP_RESOURCES)
        list(APPEND _files "${CMAKE_CURRENT_SOURCE_DIR}/${_file}")
    endforeach()

    add_executable(${target} ${_files})
    target_include_directories(${target} PRIVATE
        "${PROJECT_SOURCE_DIR}/src"
        "${PROJECT_BINARY_DIR}/src"
        "${PROJECT_BINARY_DIR}/classincludes"
    )
    target_link_libraries(${target} PRIVATE Qwt::Qwt ${QWT_APP_LIBRARIES})
endfunction()
