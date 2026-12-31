################################################################
# Qwt Widget Library
# Copyright (C) The authors
#
# This library is free software; you can redistribute it and/or
# modify it under the terms of the Qwt License, Version 1.0
################################################################

qwt_add_library(qwt
    SOURCES ${QWT_SOURCES}
    HEADERS ${QWT_HEADERS}
    PRIVATE_HEADERS ${QWT_PRIVATE_HEADERS}
    LIBRARIES ${QWT_QT_LIBRARIES}
)

target_sources(qwt PRIVATE "${QWT_EXPORT_HEADER}")

if(NOT QWT_ENABLE_SVG)
    target_compile_definitions(qwt PUBLIC QWT_NO_SVG)
endif()

if(NOT QWT_ENABLE_OPENGL)
    target_compile_definitions(qwt PUBLIC QWT_NO_OPENGL)
endif()

qwt_install_library(qwt "${QWT_EXPORT_HEADER}")
