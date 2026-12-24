################################################################
# Qwt Widget Library
# Copyright (C) 1997   Josef Wilgen
# Copyright (C) 2002   Uwe Rathmann
#
# This library is free software; you can redistribute it and/or
# modify it under the terms of the Qwt License, Version 1.0
################################################################

# Ausgabeverzeichnis eines Ziels festlegen (ohne Konfigurations-Unterordner
# bei Multi-Config-Generatoren).
function(qwt_set_target_output_dir target dir)
    set_target_properties(${target} PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${dir}"
        LIBRARY_OUTPUT_DIRECTORY "${dir}"
        ARCHIVE_OUTPUT_DIRECTORY "${dir}"
    )
    foreach(_config IN LISTS CMAKE_CONFIGURATION_TYPES)
        string(TOUPPER "${_config}" _config_upper)
        set_target_properties(${target} PROPERTIES
            RUNTIME_OUTPUT_DIRECTORY_${_config_upper} "${dir}"
            LIBRARY_OUTPUT_DIRECTORY_${_config_upper} "${dir}"
            ARCHIVE_OUTPUT_DIRECTORY_${_config_upper} "${dir}"
        )
    endforeach()
endfunction()

# Ausgabeverzeichnis für Beispiele/Playground/Tests entsprechend examples.pri.
function(qwt_configure_runtime_output_dir relative)
    if(CMAKE_CONFIGURATION_TYPES)
        foreach(_config IN LISTS CMAKE_CONFIGURATION_TYPES)
            string(TOUPPER "${_config}" _config_upper)
            if(_config STREQUAL "Debug")
                set(_dir "${CMAKE_BINARY_DIR}/${relative}/bin_debug")
            else()
                set(_dir "${CMAKE_BINARY_DIR}/${relative}/bin")
            endif()
            set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_${_config_upper} "${_dir}"
                PARENT_SCOPE)
        endforeach()
    else()
        set(CMAKE_RUNTIME_OUTPUT_DIRECTORY
            "${CMAKE_BINARY_DIR}/${relative}/bin" PARENT_SCOPE)
    endif()
endfunction()

# Eine Beispiel-/Playground-/Testanwendung hinzufügen.
function(qwt_add_application directory target)
    cmake_parse_arguments(QWT_APP "" "" "SOURCES;HEADERS;RESOURCES;LIBRARIES"
        ${ARGN})

    set(_files)
    foreach(_file IN LISTS QWT_APP_SOURCES)
        list(APPEND _files
            "${CMAKE_CURRENT_SOURCE_DIR}/${directory}/${_file}")
    endforeach()
    foreach(_file IN LISTS QWT_APP_HEADERS)
        list(APPEND _files
            "${CMAKE_CURRENT_SOURCE_DIR}/${directory}/${_file}")
    endforeach()
    foreach(_file IN LISTS QWT_APP_RESOURCES)
        list(APPEND _files
            "${CMAKE_CURRENT_SOURCE_DIR}/${directory}/${_file}")
    endforeach()

    add_executable(${target} ${_files})
    target_link_libraries(${target} PRIVATE Qwt::Qwt ${QWT_APP_LIBRARIES})

    # Im Build-Baum dieselbe RPATH-Unterstützung wie bei qmake gewährleisten.
    if(UNIX AND NOT APPLE)
        set_target_properties(${target} PROPERTIES
            BUILD_RPATH "${CMAKE_BINARY_DIR}/lib"
        )
    endif()
endfunction()
