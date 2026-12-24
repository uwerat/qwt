######################################################################
# Qwt Examples - Copyright (C) 2002 Uwe Rathmann
# This file may be used under the terms of the 3-clause BSD License
######################################################################

# Example programs.

qwt_configure_runtime_output_dir(examples)

if(QWT_ENABLE_PLOT)
    add_subdirectory(animation)
    add_subdirectory(barchart)
    add_subdirectory(cpuplot)
    add_subdirectory(curvedemo)
    add_subdirectory(distrowatch)
    add_subdirectory(friedberg)
    add_subdirectory(itemeditor)
    add_subdirectory(legends)
    add_subdirectory(stockchart)
    add_subdirectory(simpleplot)
    add_subdirectory(sinusplot)
    add_subdirectory(realtime)
    add_subdirectory(refreshtest)
    add_subdirectory(scatterplot)
    add_subdirectory(spectrogram)
    add_subdirectory(rasterview)
    add_subdirectory(tvplot)

    if(QWT_ENABLE_WIDGETS)
        add_subdirectory(bode)
        add_subdirectory(splineeditor)
        add_subdirectory(oscilloscope)
    endif()

    if(QWT_ENABLE_POLAR)
        add_subdirectory(polardemo)
        add_subdirectory(polarspectrogram)
    endif()
endif()

if(QWT_ENABLE_WIDGETS)
    add_subdirectory(sysinfo)
    add_subdirectory(radio)
    add_subdirectory(dials)
    add_subdirectory(controls)
endif()
