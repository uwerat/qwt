################################################################
# Qwt Widget Library
# Copyright (C) 1997   Josef Wilgen
# Copyright (C) 2002   Uwe Rathmann
#
# This library is free software; you can redistribute it and/or
# modify it under the terms of the Qwt License, Version 1.0
################################################################

# Designer-Plugin entsprechend designer/designer.pro.

set(_qwt_designer_sources
    "${PROJECT_SOURCE_DIR}/designer/qwt_designer_plugin.cpp"
    "${PROJECT_SOURCE_DIR}/designer/qwt_designer_plugin.qrc"
)

if(QWT_ENABLE_DESIGNER_SELF_CONTAINED)
    add_library(qwt_designer_plugin MODULE
        ${_qwt_designer_sources}
        ${QWT_HEADERS}
        ${QWT_SOURCES}
    )

    target_include_directories(qwt_designer_plugin PRIVATE
        "${PROJECT_SOURCE_DIR}/src"
        "${PROJECT_SOURCE_DIR}/classincludes"
    )

    target_link_libraries(qwt_designer_plugin PRIVATE
        ${QWT_QT_LIBRARIES}
        Qt${QT_VERSION_MAJOR}::Designer
        Qt${QT_VERSION_MAJOR}::UiPlugin
    )

    if(NOT QWT_ENABLE_SVG)
        target_compile_definitions(qwt_designer_plugin PRIVATE QWT_NO_SVG)
    endif()

    if(NOT QWT_ENABLE_OPENGL)
        target_compile_definitions(qwt_designer_plugin PRIVATE QWT_NO_OPENGL)
    endif()
else()
    add_library(qwt_designer_plugin MODULE ${_qwt_designer_sources})

    target_link_libraries(qwt_designer_plugin PRIVATE
        Qwt::Qwt
        Qt${QT_VERSION_MAJOR}::Designer
        Qt${QT_VERSION_MAJOR}::UiPlugin
    )

    # Entspricht QMAKE_RPATHDIR *= $${QWT_INSTALL_LIBS}.
    if(UNIX AND NOT APPLE)
        set_target_properties(qwt_designer_plugin PROPERTIES
            INSTALL_RPATH "${CMAKE_INSTALL_FULL_LIBDIR}"
        )
    endif()
endif()

if(NOT QWT_ENABLE_PLOT)
    target_compile_definitions(qwt_designer_plugin PRIVATE NO_QWT_PLOT)
endif()

if(NOT QWT_ENABLE_POLAR)
    target_compile_definitions(qwt_designer_plugin PRIVATE NO_QWT_POLAR)
endif()

if(NOT QWT_ENABLE_WIDGETS)
    target_compile_definitions(qwt_designer_plugin PRIVATE NO_QWT_WIDGETS)
endif()

qwt_set_target_output_dir(qwt_designer_plugin
    "${CMAKE_BINARY_DIR}/plugins/designer")

# Entspricht designer_defines.prf (CONFIG += plugin).
target_compile_definitions(qwt_designer_plugin PRIVATE
    QDESIGNER_EXPORT_WIDGETS
)

install(TARGETS qwt_designer_plugin
    RUNTIME DESTINATION plugins/designer
    LIBRARY DESTINATION plugins/designer
    ARCHIVE DESTINATION plugins/designer
)
