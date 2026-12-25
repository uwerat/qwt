################################################################
# Qwt Widget Library
# Copyright (C) 1997   Josef Wilgen
# Copyright (C) 2002   Uwe Rathmann
#
# This library is free software; you can redistribute it and/or
# modify it under the terms of the Qwt License, Version 1.0
################################################################

# Designer plugin.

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
        "${PROJECT_BINARY_DIR}/src"
    )

    # Qwt is compiled into the plugin; use empty export macros.
    target_compile_definitions(qwt_designer_plugin PRIVATE QWT_STATIC_DEFINE)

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

    # Set the install RPATH to the library directory.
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

# Mark Qwt widgets as plugin export.
target_compile_definitions(qwt_designer_plugin PRIVATE
    QDESIGNER_EXPORT_WIDGETS
)

install(TARGETS qwt_designer_plugin
    RUNTIME DESTINATION plugins/designer
    LIBRARY DESTINATION plugins/designer
    ARCHIVE DESTINATION plugins/designer
)
