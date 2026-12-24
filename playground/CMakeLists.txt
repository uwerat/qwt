######################################################################
# Qwt Examples - Copyright (C) 2002 Uwe Rathmann
# This file may be used under the terms of the 3-clause BSD License
######################################################################

# Playground programs.

qwt_configure_runtime_output_dir(playground)

if(QWT_ENABLE_PLOT)
    add_subdirectory(plotmatrix)
    add_subdirectory(timescale)
    add_subdirectory(scaleengine)
    add_subdirectory(rescaler)
    add_subdirectory(shapes)
    add_subdirectory(curvetracker)
    add_subdirectory(vectorfield)
    add_subdirectory(symbols)

    # The SVG examples only need the Qt SVG module, not QwtSvg.
    if(NOT TARGET Qt${QT_VERSION_MAJOR}::Svg)
        find_package(Qt${QT_VERSION_MAJOR} QUIET COMPONENTS Svg)
    endif()

    if(TARGET Qt${QT_VERSION_MAJOR}::Svg)
        add_subdirectory(svgmap)
        add_subdirectory(graphicscale)
    endif()
endif()
