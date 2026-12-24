################################################################
# Qwt Widget Library
# Copyright (C) 1997   Josef Wilgen
# Copyright (C) 2002   Uwe Rathmann
#
# This library is free software; you can redistribute it and/or
# modify it under the terms of the Qwt License, Version 1.0
################################################################

# Bibliotheksziel entsprechend src/src.pro.

if(QWT_BUILD_SHARED)
    add_library(qwt SHARED ${QWT_SOURCES} ${QWT_HEADERS})
else()
    add_library(qwt STATIC ${QWT_SOURCES} ${QWT_HEADERS})
endif()

add_library(Qwt::Qwt ALIAS qwt)

set_target_properties(qwt PROPERTIES
    OUTPUT_NAME qwt
    EXPORT_NAME Qwt
    VERSION "${PROJECT_VERSION}"
    # Wie bei qmake wird die SONAME bei jeder Minor-Version erhöht.
    SOVERSION "${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}"
    POSITION_INDEPENDENT_CODE ON
)

# Entspricht qwtLibraryTarget() in qwtfunctions.pri: Debug-Bibliotheken
# erhalten auf Windows das Suffix "d".
if(WIN32)
    set_target_properties(qwt PROPERTIES DEBUG_POSTFIX d)
endif()

qwt_set_target_output_dir(qwt "${CMAKE_BINARY_DIR}/lib")

if(QWT_USE_FRAMEWORK)
    set(_qwt_install_include
        "${CMAKE_INSTALL_LIBDIR}/qwt.framework/Headers")
else()
    set(_qwt_install_include "${CMAKE_INSTALL_INCLUDEDIR}")
endif()

target_include_directories(qwt PUBLIC
    "$<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/src>"
    "$<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/classincludes>"
    "$<INSTALL_INTERFACE:${_qwt_install_include}>"
)

if(QWT_USE_FRAMEWORK)
    # Die Klassenweiterleitungen werden zusätzlich nach include installiert.
    target_include_directories(qwt PUBLIC
        "$<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>"
    )
endif()

target_link_libraries(qwt PUBLIC ${QWT_QT_LIBRARIES})

if(QWT_BUILD_SHARED)
    target_compile_definitions(qwt PUBLIC QT_DLL QWT_DLL)
    if(WIN32)
        target_compile_definitions(qwt PRIVATE QWT_MAKEDLL)
    endif()
endif()

if(NOT QWT_ENABLE_SVG)
    target_compile_definitions(qwt PUBLIC QWT_NO_SVG)
endif()

if(NOT QWT_ENABLE_OPENGL)
    target_compile_definitions(qwt PUBLIC QWT_NO_OPENGL)
endif()

if(QWT_USE_FRAMEWORK)
    set_target_properties(qwt PROPERTIES
        FRAMEWORK TRUE
        FRAMEWORK_VERSION
            "${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}"
        MACOSX_FRAMEWORK_IDENTIFIER "org.qwt.Qwt"
        PUBLIC_HEADER "${QWT_HEADERS}"
    )
endif()

install(TARGETS qwt
    EXPORT QwtTargets
    RUNTIME DESTINATION "${CMAKE_INSTALL_LIBDIR}"
    LIBRARY DESTINATION "${CMAKE_INSTALL_LIBDIR}"
    ARCHIVE DESTINATION "${CMAKE_INSTALL_LIBDIR}"
    FRAMEWORK DESTINATION "${CMAKE_INSTALL_LIBDIR}"
)

if(NOT QWT_USE_FRAMEWORK)
    install(FILES ${QWT_HEADERS}
        DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}"
    )
endif()

install(EXPORT QwtTargets
    FILE QwtTargets.cmake
    NAMESPACE Qwt::
    DESTINATION "${CMAKE_INSTALL_LIBDIR}/cmake/Qwt"
)
