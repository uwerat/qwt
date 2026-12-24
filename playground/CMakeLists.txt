######################################################################
# Qwt Examples - Copyright (C) 2002 Uwe Rathmann
# This file may be used under the terms of the 3-clause BSD License
######################################################################

# Playground-Programme entsprechend playground/playground.pro.

qwt_configure_runtime_output_dir(playground)

if(QWT_ENABLE_PLOT)
    qwt_add_application(plotmatrix plotmatrix
        HEADERS PlotMatrix.h
        SOURCES PlotMatrix.cpp main.cpp
    )

    qwt_add_application(timescale timescale
        HEADERS Panel.h Plot.h MainWindow.h
        SOURCES Panel.cpp Plot.cpp MainWindow.cpp main.cpp
    )

    qwt_add_application(scaleengine scaleengine
        HEADERS TransformPlot.h Plot.h MainWindow.h
        SOURCES TransformPlot.cpp Plot.cpp MainWindow.cpp main.cpp
    )

    qwt_add_application(rescaler rescaler
        HEADERS MainWindow.h Plot.h
        SOURCES MainWindow.cpp Plot.cpp main.cpp
    )

    qwt_add_application(shapes shapes
        SOURCES main.cpp
    )

    qwt_add_application(curvetracker curvetracker
        HEADERS CurveTracker.h Plot.h
        SOURCES CurveTracker.cpp Plot.cpp main.cpp
    )

    qwt_add_application(vectorfield vectorfield
        SOURCES main.cpp
    )

    qwt_add_application(symbols symbols
        SOURCES main.cpp
    )

    # Die SVG-Beispiele benötigen nur das Qt-SVG-Modul, nicht QwtSvg.
    if(NOT TARGET Qt${QT_VERSION_MAJOR}::Svg)
        find_package(Qt${QT_VERSION_MAJOR} QUIET COMPONENTS Svg)
    endif()

    if(TARGET Qt${QT_VERSION_MAJOR}::Svg)
        qwt_add_application(svgmap svgmap
            HEADERS Plot.h
            SOURCES Plot.cpp main.cpp
            RESOURCES svgmap.qrc
            LIBRARIES Qt${QT_VERSION_MAJOR}::Svg
        )

        qwt_add_application(graphicscale graphicscale
            HEADERS Canvas.h MainWindow.h
            SOURCES Canvas.cpp MainWindow.cpp main.cpp
            LIBRARIES Qt${QT_VERSION_MAJOR}::Svg
        )
    endif()
endif()
