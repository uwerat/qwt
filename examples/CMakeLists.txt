######################################################################
# Qwt Examples - Copyright (C) The authors
# This file may be used under the terms of the 3-clause BSD License
######################################################################

# Example programs.

if(QWT_ENABLE_PLOT)
    qwt_add_application(animation GUI
        HEADERS animation/Plot.h
        SOURCES animation/Plot.cpp animation/main.cpp
    )

    qwt_add_application(barchart GUI
        HEADERS barchart/BarChart.h
        SOURCES barchart/BarChart.cpp barchart/main.cpp
    )

    qwt_add_application(cpuplot GUI
        HEADERS cpuplot/CpuStat.h cpuplot/CpuPlot.h cpuplot/CpuPieMarker.h
        SOURCES cpuplot/CpuPlot.cpp cpuplot/CpuStat.cpp cpuplot/CpuPieMarker.cpp cpuplot/main.cpp
    )

    qwt_add_application(curvedemo GUI
        SOURCES curvedemo/main.cpp
    )

    qwt_add_application(distrowatch GUI
        HEADERS distrowatch/BarChart.h
        SOURCES distrowatch/BarChart.cpp distrowatch/main.cpp
    )

    qwt_add_application(friedberg GUI
        HEADERS friedberg/Plot.h friedberg/Friedberg2007.h
        SOURCES friedberg/Friedberg2007.cpp friedberg/Plot.cpp friedberg/main.cpp
    )

    qwt_add_application(itemeditor GUI
        HEADERS itemeditor/Editor.h itemeditor/ShapeFactory.h itemeditor/Plot.h
        SOURCES itemeditor/Editor.cpp itemeditor/ShapeFactory.cpp itemeditor/Plot.cpp itemeditor/main.cpp
    )

    qwt_add_application(legends GUI
        HEADERS legends/MainWindow.h legends/Panel.h legends/Settings.h legends/Plot.h
        SOURCES legends/MainWindow.cpp legends/Panel.cpp legends/Plot.cpp legends/main.cpp
    )

    qwt_add_application(stockchart GUI
        HEADERS stockchart/Legend.h stockchart/GridItem.h stockchart/Plot.h stockchart/QuoteFactory.h
        SOURCES stockchart/Legend.cpp stockchart/GridItem.cpp stockchart/Plot.cpp stockchart/QuoteFactory.cpp stockchart/main.cpp
    )

    qwt_add_application(simpleplot GUI
        SOURCES simpleplot/main.cpp
    )

    qwt_add_application(sinusplot GUI
        SOURCES sinusplot/main.cpp
    )

    qwt_add_application(realtime GUI
        HEADERS realtime/ScrollZoomer.h realtime/ScrollBar.h realtime/IncrementalPlot.h realtime/RandomPlot.h
                realtime/MainWindow.h
        SOURCES realtime/ScrollZoomer.cpp realtime/ScrollBar.cpp realtime/IncrementalPlot.cpp realtime/RandomPlot.cpp
                realtime/MainWindow.cpp realtime/main.cpp
    )

    qwt_add_application(refreshtest GUI
        HEADERS refreshtest/Settings.h refreshtest/CircularBuffer.h refreshtest/Panel.h refreshtest/Plot.h refreshtest/MainWindow.h
        SOURCES refreshtest/CircularBuffer.cpp refreshtest/Panel.cpp refreshtest/Plot.cpp refreshtest/MainWindow.cpp refreshtest/main.cpp
    )

    qwt_add_application(scatterplot GUI
        HEADERS scatterplot/Plot.h
        SOURCES scatterplot/Plot.cpp scatterplot/main.cpp
    )

    qwt_add_application(spectrogram GUI
        HEADERS spectrogram/Plot.h
        SOURCES spectrogram/Plot.cpp spectrogram/main.cpp
    )

    qwt_add_application(rasterview GUI
        HEADERS rasterview/Plot.h
        SOURCES rasterview/Plot.cpp rasterview/main.cpp
    )

    qwt_add_application(tvplot GUI
        HEADERS tvplot/TVPlot.h
        SOURCES tvplot/TVPlot.cpp tvplot/main.cpp
    )

    if(QWT_ENABLE_CONTROLS)
        qwt_add_application(bode GUI
            HEADERS bode/MainWindow.h bode/Plot.h bode/ComplexNumber.h bode/Pixmaps.h
            SOURCES bode/Plot.cpp bode/MainWindow.cpp bode/main.cpp
        )

        qwt_add_application(splineeditor GUI
            HEADERS splineeditor/ScalePicker.h splineeditor/CanvasPicker.h splineeditor/Plot.h
            SOURCES splineeditor/ScalePicker.cpp splineeditor/CanvasPicker.cpp splineeditor/Plot.cpp splineeditor/main.cpp
        )

        qwt_add_application(oscilloscope GUI
            HEADERS oscilloscope/SignalData.h oscilloscope/Plot.h oscilloscope/Knob.h oscilloscope/WheelBox.h oscilloscope/SamplingThread.h
                    oscilloscope/MainWindow.h
            SOURCES oscilloscope/SignalData.cpp oscilloscope/Plot.cpp oscilloscope/Knob.cpp oscilloscope/WheelBox.cpp oscilloscope/SamplingThread.cpp
                    oscilloscope/MainWindow.cpp oscilloscope/main.cpp
        )
    endif()

    if(QWT_ENABLE_POLAR)
        qwt_add_application(polardemo GUI
            HEADERS polardemo/Pixmaps.h polardemo/PlotBox.h polardemo/Plot.h polardemo/SettingsEditor.h
            SOURCES polardemo/PlotBox.cpp polardemo/Plot.cpp polardemo/SettingsEditor.cpp polardemo/main.cpp
        )

        qwt_add_application(polarspectrogram GUI
            HEADERS polarspectrogram/Plot.h polarspectrogram/PlotWindow.h
            SOURCES polarspectrogram/Plot.cpp polarspectrogram/PlotWindow.cpp polarspectrogram/main.cpp
        )
    endif()
endif()

if(QWT_ENABLE_CONTROLS)
    qwt_add_application(sysinfo GUI
        SOURCES sysinfo/main.cpp
    )

    qwt_add_application(radio GUI
        HEADERS radio/AmplifierBox.h radio/TunerBox.h
        SOURCES radio/AmplifierBox.cpp radio/TunerBox.cpp radio/main.cpp
    )

    qwt_add_application(dials GUI
        HEADERS dials/AttitudeIndicator.h dials/SpeedoMeter.h dials/CockpitGrid.h dials/CompassGrid.h
        SOURCES dials/AttitudeIndicator.cpp dials/SpeedoMeter.cpp dials/CockpitGrid.cpp
                dials/CompassGrid.cpp dials/main.cpp
    )

    qwt_add_application(controls GUI
        HEADERS controls/SliderBox.h controls/SliderTab.h controls/WheelBox.h controls/WheelTab.h controls/KnobBox.h controls/KnobTab.h
                controls/DialBox.h controls/DialTab.h
        SOURCES controls/SliderBox.cpp controls/SliderTab.cpp controls/WheelBox.cpp controls/WheelTab.cpp controls/KnobBox.cpp
                controls/KnobTab.cpp controls/DialBox.cpp controls/DialTab.cpp controls/main.cpp
    )
endif()
