################################################################
# Qwt Widget Library
# Copyright (C) 1997   Josef Wilgen
# Copyright (C) 2002   Uwe Rathmann
#
# This library is free software; you can redistribute it and/or
# modify it under the terms of the Qwt License, Version 1.0
################################################################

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
    target_link_libraries(${target} PRIVATE Qwt::Qwt ${QWT_APP_LIBRARIES})
endfunction()
