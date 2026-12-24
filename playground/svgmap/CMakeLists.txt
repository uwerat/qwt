######################################################################
# Qwt Examples - Copyright (C) 2002 Uwe Rathmann
# This file may be used under the terms of the 3-clause BSD License
######################################################################

qwt_add_application(svgmap
    HEADERS Plot.h
    SOURCES Plot.cpp main.cpp
    RESOURCES svgmap.qrc
    LIBRARIES Qt${QT_VERSION_MAJOR}::Svg
)
