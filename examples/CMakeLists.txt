######################################################################
# Qwt Examples - Copyright (C) 2002 Uwe Rathmann
# This file may be used under the terms of the 3-clause BSD License
######################################################################

# Beispielprogramme entsprechend examples/examples.pro.

qwt_configure_runtime_output_dir(examples)

if(QWT_ENABLE_PLOT)
    qwt_add_application(animation animation
        HEADERS Plot.h
        SOURCES Plot.cpp main.cpp
    )

    qwt_add_application(barchart barchart
        HEADERS BarChart.h
        SOURCES BarChart.cpp main.cpp
    )

    qwt_add_application(cpuplot cpuplot
        HEADERS CpuStat.h CpuPlot.h CpuPieMarker.h
        SOURCES CpuPlot.cpp CpuStat.cpp CpuPieMarker.cpp main.cpp
    )

    qwt_add_application(curvedemo curvedemo
        SOURCES main.cpp
    )

    qwt_add_application(distrowatch distrowatch
        HEADERS BarChart.h
        SOURCES BarChart.cpp main.cpp
    )

    qwt_add_application(friedberg friedberg
        HEADERS Plot.h Friedberg2007.h
        SOURCES Friedberg2007.cpp Plot.cpp main.cpp
    )

    qwt_add_application(itemeditor itemeditor
        HEADERS Editor.h ShapeFactory.h Plot.h
        SOURCES Editor.cpp ShapeFactory.cpp Plot.cpp main.cpp
    )

    qwt_add_application(legends legends
        HEADERS MainWindow.h Panel.h Settings.h Plot.h
        SOURCES MainWindow.cpp Panel.cpp Plot.cpp main.cpp
    )

    qwt_add_application(stockchart stockchart
        HEADERS Legend.h GridItem.h Plot.h QuoteFactory.h
        SOURCES Legend.cpp GridItem.cpp Plot.cpp QuoteFactory.cpp main.cpp
    )

    qwt_add_application(simpleplot simpleplot
        SOURCES main.cpp
    )

    qwt_add_application(sinusplot sinusplot
        SOURCES main.cpp
    )

    qwt_add_application(realtime realtime
        HEADERS ScrollZoomer.h ScrollBar.h IncrementalPlot.h
                RandomPlot.h MainWindow.h
        SOURCES ScrollZoomer.cpp ScrollBar.cpp IncrementalPlot.cpp
                RandomPlot.cpp MainWindow.cpp main.cpp
    )

    qwt_add_application(refreshtest refreshtest
        HEADERS Settings.h CircularBuffer.h Panel.h Plot.h MainWindow.h
        SOURCES CircularBuffer.cpp Panel.cpp Plot.cpp MainWindow.cpp main.cpp
    )

    qwt_add_application(scatterplot scatterplot
        HEADERS Plot.h
        SOURCES Plot.cpp main.cpp
    )

    qwt_add_application(spectrogram spectrogram
        HEADERS Plot.h
        SOURCES Plot.cpp main.cpp
    )

    qwt_add_application(rasterview rasterview
        HEADERS Plot.h
        SOURCES Plot.cpp main.cpp
    )

    qwt_add_application(tvplot tvplot
        HEADERS TVPlot.h
        SOURCES TVPlot.cpp main.cpp
    )

    if(QWT_ENABLE_WIDGETS)
        qwt_add_application(bode bode
            HEADERS MainWindow.h Plot.h ComplexNumber.h Pixmaps.h
            SOURCES Plot.cpp MainWindow.cpp main.cpp
        )

        qwt_add_application(splineeditor splineeditor
            HEADERS ScalePicker.h CanvasPicker.h Plot.h
            SOURCES ScalePicker.cpp CanvasPicker.cpp Plot.cpp main.cpp
        )

        qwt_add_application(oscilloscope oscilloscope
            HEADERS SignalData.h Plot.h Knob.h WheelBox.h
                    SamplingThread.h MainWindow.h
            SOURCES SignalData.cpp Plot.cpp Knob.cpp WheelBox.cpp
                    SamplingThread.cpp MainWindow.cpp main.cpp
        )
    endif()

    if(QWT_ENABLE_POLAR)
        qwt_add_application(polardemo polardemo
            HEADERS Pixmaps.h PlotBox.h Plot.h SettingsEditor.h
            SOURCES PlotBox.cpp Plot.cpp SettingsEditor.cpp main.cpp
        )

        qwt_add_application(polarspectrogram polarspectrogram
            HEADERS Plot.h PlotWindow.h
            SOURCES Plot.cpp PlotWindow.cpp main.cpp
        )
    endif()
endif()

if(QWT_ENABLE_WIDGETS)
    qwt_add_application(sysinfo sysinfo
        SOURCES main.cpp
    )

    qwt_add_application(radio radio
        HEADERS AmplifierBox.h TunerBox.h
        SOURCES AmplifierBox.cpp TunerBox.cpp main.cpp
    )

    qwt_add_application(dials dials
        HEADERS AttitudeIndicator.h SpeedoMeter.h
                CockpitGrid.h CompassGrid.h
        SOURCES AttitudeIndicator.cpp SpeedoMeter.cpp
                CockpitGrid.cpp CompassGrid.cpp main.cpp
    )

    qwt_add_application(controls controls
        HEADERS SliderBox.h SliderTab.h WheelBox.h WheelTab.h
                KnobBox.h KnobTab.h DialBox.h DialTab.h
        SOURCES SliderBox.cpp SliderTab.cpp WheelBox.cpp WheelTab.cpp
                KnobBox.cpp KnobTab.cpp DialBox.cpp DialTab.cpp main.cpp
    )
endif()
