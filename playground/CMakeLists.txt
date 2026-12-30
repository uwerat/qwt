######################################################################
# Qwt Examples - Copyright (C) The authors
# This file may be used under the terms of the 3-clause BSD License
######################################################################

# Playground programs.

if(QWT_ENABLE_PLOT)
    qwt_add_application(plotmatrix GUI
        HEADERS plotmatrix/PlotMatrix.h
        SOURCES plotmatrix/PlotMatrix.cpp plotmatrix/main.cpp
    )

    qwt_add_application(timescale GUI
        HEADERS timescale/Panel.h timescale/Plot.h timescale/MainWindow.h
        SOURCES timescale/Panel.cpp timescale/Plot.cpp timescale/MainWindow.cpp timescale/main.cpp
    )

    qwt_add_application(scaleengine GUI
        HEADERS scaleengine/TransformPlot.h scaleengine/Plot.h scaleengine/MainWindow.h
        SOURCES scaleengine/TransformPlot.cpp scaleengine/Plot.cpp scaleengine/MainWindow.cpp scaleengine/main.cpp
    )

    qwt_add_application(rescaler GUI
        HEADERS rescaler/MainWindow.h rescaler/Plot.h
        SOURCES rescaler/MainWindow.cpp rescaler/Plot.cpp rescaler/main.cpp
    )

    qwt_add_application(shapes GUI
        SOURCES shapes/main.cpp
    )

    qwt_add_application(curvetracker GUI
        HEADERS curvetracker/CurveTracker.h curvetracker/Plot.h
        SOURCES curvetracker/CurveTracker.cpp curvetracker/Plot.cpp curvetracker/main.cpp
    )

    qwt_add_application(vectorfield GUI
        SOURCES vectorfield/main.cpp
    )

    qwt_add_application(symbols GUI
        SOURCES symbols/main.cpp
    )

    # The SVG examples only need the Qt SVG module, not QwtSvg.
    if(NOT TARGET Qt${QT_VERSION_MAJOR}::Svg)
        find_package(Qt${QT_VERSION_MAJOR} QUIET COMPONENTS Svg)
    endif()

    if(TARGET Qt${QT_VERSION_MAJOR}::Svg)
        qwt_add_application(svgmap GUI
            HEADERS svgmap/Plot.h
            SOURCES svgmap/Plot.cpp svgmap/main.cpp
            RESOURCES svgmap/svgmap.qrc
            LIBRARIES Qt${QT_VERSION_MAJOR}::Svg
        )

        qwt_add_application(graphicscale GUI
            HEADERS graphicscale/Canvas.h graphicscale/MainWindow.h
            SOURCES graphicscale/Canvas.cpp graphicscale/MainWindow.cpp graphicscale/main.cpp
            LIBRARIES Qt${QT_VERSION_MAJOR}::Svg
        )
    endif()
endif()
