######################################################################
# Qwt Examples - Copyright (C) 2002 Uwe Rathmann
# This file may be used under the terms of the 3-clause BSD License
######################################################################

qwt_add_application(graphicscale
    HEADERS Canvas.h MainWindow.h
    SOURCES Canvas.cpp MainWindow.cpp main.cpp
    LIBRARIES Qt${QT_VERSION_MAJOR}::Svg
)
