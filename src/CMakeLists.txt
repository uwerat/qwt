################################################################
# Qwt Widget Library
# Copyright (C) 1997   Josef Wilgen
# Copyright (C) 2002   Uwe Rathmann
#
# This library is free software; you can redistribute it and/or
# modify it under the terms of the Qwt License, Version 1.0
################################################################

# Source and header lists of the Qwt library.

set(_qwt_src_dir "${PROJECT_SOURCE_DIR}/src")

set(QWT_HEADERS
    "${_qwt_src_dir}/qwt_utils.h"
    "${_qwt_src_dir}/qwt_math_utils.h"
    "${_qwt_src_dir}/qwt_abstract_scale_draw.h"
    "${_qwt_src_dir}/qwt_bezier.h"
    "${_qwt_src_dir}/qwt_clipper.h"
    "${_qwt_src_dir}/qwt_color_map.h"
    "${_qwt_src_dir}/qwt_column_symbol.h"
    "${_qwt_src_dir}/qwt_date.h"
    "${_qwt_src_dir}/qwt_date_scale_draw.h"
    "${_qwt_src_dir}/qwt_date_scale_engine.h"
    "${_qwt_src_dir}/qwt_dyngrid_layout.h"
    "${_qwt_src_dir}/qwt_global.h"
    "${_qwt_src_dir}/qwt_graphic.h"
    "${_qwt_src_dir}/qwt_interval.h"
    "${_qwt_src_dir}/qwt_interval_symbol.h"
    "${_qwt_src_dir}/qwt_math.h"
    "${_qwt_src_dir}/qwt_magnifier.h"
    "${_qwt_src_dir}/qwt_null_paintdevice.h"
    "${_qwt_src_dir}/qwt_painter.h"
    "${_qwt_src_dir}/qwt_painter_command.h"
    "${_qwt_src_dir}/qwt_panner.h"
    "${_qwt_src_dir}/qwt_picker.h"
    "${_qwt_src_dir}/qwt_picker_machine.h"
    "${_qwt_src_dir}/qwt_point_3d.h"
    "${_qwt_src_dir}/qwt_point_polar.h"
    "${_qwt_src_dir}/qwt_qt_compat.h"
    "${_qwt_src_dir}/qwt_round_scale_draw.h"
    "${_qwt_src_dir}/qwt_scale_div.h"
    "${_qwt_src_dir}/qwt_scale_draw.h"
    "${_qwt_src_dir}/qwt_scale_engine.h"
    "${_qwt_src_dir}/qwt_scale_map.h"
    "${_qwt_src_dir}/qwt_spline.h"
    "${_qwt_src_dir}/qwt_spline_basis.h"
    "${_qwt_src_dir}/qwt_spline_parametrization.h"
    "${_qwt_src_dir}/qwt_spline_local.h"
    "${_qwt_src_dir}/qwt_spline_cubic.h"
    "${_qwt_src_dir}/qwt_spline_pleasing.h"
    "${_qwt_src_dir}/qwt_spline_polynomial.h"
    "${_qwt_src_dir}/qwt_symbol.h"
    "${_qwt_src_dir}/qwt_system_clock.h"
    "${_qwt_src_dir}/qwt_text_engine.h"
    "${_qwt_src_dir}/qwt_text_label.h"
    "${_qwt_src_dir}/qwt_text.h"
    "${_qwt_src_dir}/qwt_transform.h"
    "${_qwt_src_dir}/qwt_widget_overlay.h"
)

# Internal headers: used to build Qwt, but not installed.
set(QWT_PRIVATE_HEADERS
    "${_qwt_src_dir}/qwt_pixel_matrix.h"
)

set(QWT_SOURCES
    "${_qwt_src_dir}/qwt_utils.cpp"
    "${_qwt_src_dir}/qwt_abstract_scale_draw.cpp"
    "${_qwt_src_dir}/qwt_bezier.cpp"
    "${_qwt_src_dir}/qwt_clipper.cpp"
    "${_qwt_src_dir}/qwt_color_map.cpp"
    "${_qwt_src_dir}/qwt_column_symbol.cpp"
    "${_qwt_src_dir}/qwt_date.cpp"
    "${_qwt_src_dir}/qwt_date_scale_draw.cpp"
    "${_qwt_src_dir}/qwt_date_scale_engine.cpp"
    "${_qwt_src_dir}/qwt_dyngrid_layout.cpp"
    "${_qwt_src_dir}/qwt_event_pattern.cpp"
    "${_qwt_src_dir}/qwt_graphic.cpp"
    "${_qwt_src_dir}/qwt_interval.cpp"
    "${_qwt_src_dir}/qwt_interval_symbol.cpp"
    "${_qwt_src_dir}/qwt_math.cpp"
    "${_qwt_src_dir}/qwt_magnifier.cpp"
    "${_qwt_src_dir}/qwt_null_paintdevice.cpp"
    "${_qwt_src_dir}/qwt_painter.cpp"
    "${_qwt_src_dir}/qwt_painter_command.cpp"
    "${_qwt_src_dir}/qwt_panner.cpp"
    "${_qwt_src_dir}/qwt_picker.cpp"
    "${_qwt_src_dir}/qwt_picker_machine.cpp"
    "${_qwt_src_dir}/qwt_pixel_matrix.cpp"
    "${_qwt_src_dir}/qwt_point_3d.cpp"
    "${_qwt_src_dir}/qwt_point_polar.cpp"
    "${_qwt_src_dir}/qwt_round_scale_draw.cpp"
    "${_qwt_src_dir}/qwt_scale_div.cpp"
    "${_qwt_src_dir}/qwt_scale_draw.cpp"
    "${_qwt_src_dir}/qwt_scale_map.cpp"
    "${_qwt_src_dir}/qwt_scale_engine.cpp"
    "${_qwt_src_dir}/qwt_spline.cpp"
    "${_qwt_src_dir}/qwt_spline_basis.cpp"
    "${_qwt_src_dir}/qwt_spline_parametrization.cpp"
    "${_qwt_src_dir}/qwt_spline_local.cpp"
    "${_qwt_src_dir}/qwt_spline_cubic.cpp"
    "${_qwt_src_dir}/qwt_spline_pleasing.cpp"
    "${_qwt_src_dir}/qwt_spline_polynomial.cpp"
    "${_qwt_src_dir}/qwt_symbol.cpp"
    "${_qwt_src_dir}/qwt_system_clock.cpp"
    "${_qwt_src_dir}/qwt_text_engine.cpp"
    "${_qwt_src_dir}/qwt_text_label.cpp"
    "${_qwt_src_dir}/qwt_text.cpp"
    "${_qwt_src_dir}/qwt_transform.cpp"
    "${_qwt_src_dir}/qwt_widget_overlay.cpp"
)

if(QWT_ENABLE_PLOT)
    list(APPEND QWT_HEADERS
        "${_qwt_src_dir}/qwt_axis.h"
        "${_qwt_src_dir}/qwt_axis_id.h"
        "${_qwt_src_dir}/qwt_curve_fitter.h"
        "${_qwt_src_dir}/qwt_spline_curve_fitter.h"
        "${_qwt_src_dir}/qwt_weeding_curve_fitter.h"
        "${_qwt_src_dir}/qwt_event_pattern.h"
        "${_qwt_src_dir}/qwt_abstract_legend.h"
        "${_qwt_src_dir}/qwt_legend.h"
        "${_qwt_src_dir}/qwt_legend_data.h"
        "${_qwt_src_dir}/qwt_legend_label.h"
        "${_qwt_src_dir}/qwt_plot.h"
        "${_qwt_src_dir}/qwt_plot_renderer.h"
        "${_qwt_src_dir}/qwt_plot_curve.h"
        "${_qwt_src_dir}/qwt_plot_dict.h"
        "${_qwt_src_dir}/qwt_plot_directpainter.h"
        "${_qwt_src_dir}/qwt_plot_graphicitem.h"
        "${_qwt_src_dir}/qwt_plot_grid.h"
        "${_qwt_src_dir}/qwt_plot_histogram.h"
        "${_qwt_src_dir}/qwt_plot_item.h"
        "${_qwt_src_dir}/qwt_plot_barchart_layout.h"
        "${_qwt_src_dir}/qwt_plot_barchart.h"
        "${_qwt_src_dir}/qwt_plot_multi_barchart.h"
        "${_qwt_src_dir}/qwt_plot_intervalcurve.h"
        "${_qwt_src_dir}/qwt_plot_tradingcurve.h"
        "${_qwt_src_dir}/qwt_plot_layout.h"
        "${_qwt_src_dir}/qwt_plot_marker.h"
        "${_qwt_src_dir}/qwt_plot_zoneitem.h"
        "${_qwt_src_dir}/qwt_plot_textlabel.h"
        "${_qwt_src_dir}/qwt_plot_rasteritem.h"
        "${_qwt_src_dir}/qwt_plot_spectrogram.h"
        "${_qwt_src_dir}/qwt_plot_spectrocurve.h"
        "${_qwt_src_dir}/qwt_plot_scaleitem.h"
        "${_qwt_src_dir}/qwt_plot_legenditem.h"
        "${_qwt_src_dir}/qwt_plot_seriesitem.h"
        "${_qwt_src_dir}/qwt_plot_shapeitem.h"
        "${_qwt_src_dir}/qwt_plot_vectorfield.h"
        "${_qwt_src_dir}/qwt_plot_abstract_canvas.h"
        "${_qwt_src_dir}/qwt_plot_canvas.h"
        "${_qwt_src_dir}/qwt_plot_panner.h"
        "${_qwt_src_dir}/qwt_plot_picker.h"
        "${_qwt_src_dir}/qwt_plot_zoomer.h"
        "${_qwt_src_dir}/qwt_plot_magnifier.h"
        "${_qwt_src_dir}/qwt_plot_rescaler.h"
        "${_qwt_src_dir}/qwt_point_mapper.h"
        "${_qwt_src_dir}/qwt_raster_data.h"
        "${_qwt_src_dir}/qwt_matrix_raster_data.h"
        "${_qwt_src_dir}/qwt_vectorfield_symbol.h"
        "${_qwt_src_dir}/qwt_sampling_thread.h"
        "${_qwt_src_dir}/qwt_samples.h"
        "${_qwt_src_dir}/qwt_series_data.h"
        "${_qwt_src_dir}/qwt_series_store.h"
        "${_qwt_src_dir}/qwt_point_data.h"
        "${_qwt_src_dir}/qwt_scale_widget.h"
    )

    list(APPEND QWT_SOURCES
        "${_qwt_src_dir}/qwt_curve_fitter.cpp"
        "${_qwt_src_dir}/qwt_spline_curve_fitter.cpp"
        "${_qwt_src_dir}/qwt_weeding_curve_fitter.cpp"
        "${_qwt_src_dir}/qwt_abstract_legend.cpp"
        "${_qwt_src_dir}/qwt_legend.cpp"
        "${_qwt_src_dir}/qwt_legend_data.cpp"
        "${_qwt_src_dir}/qwt_legend_label.cpp"
        "${_qwt_src_dir}/qwt_plot.cpp"
        "${_qwt_src_dir}/qwt_plot_renderer.cpp"
        "${_qwt_src_dir}/qwt_plot_axis.cpp"
        "${_qwt_src_dir}/qwt_plot_curve.cpp"
        "${_qwt_src_dir}/qwt_plot_dict.cpp"
        "${_qwt_src_dir}/qwt_plot_directpainter.cpp"
        "${_qwt_src_dir}/qwt_plot_graphicitem.cpp"
        "${_qwt_src_dir}/qwt_plot_grid.cpp"
        "${_qwt_src_dir}/qwt_plot_histogram.cpp"
        "${_qwt_src_dir}/qwt_plot_item.cpp"
        "${_qwt_src_dir}/qwt_plot_barchart_layout.cpp"
        "${_qwt_src_dir}/qwt_plot_barchart.cpp"
        "${_qwt_src_dir}/qwt_plot_multi_barchart.cpp"
        "${_qwt_src_dir}/qwt_plot_intervalcurve.cpp"
        "${_qwt_src_dir}/qwt_plot_zoneitem.cpp"
        "${_qwt_src_dir}/qwt_plot_tradingcurve.cpp"
        "${_qwt_src_dir}/qwt_plot_spectrogram.cpp"
        "${_qwt_src_dir}/qwt_plot_spectrocurve.cpp"
        "${_qwt_src_dir}/qwt_plot_scaleitem.cpp"
        "${_qwt_src_dir}/qwt_plot_legenditem.cpp"
        "${_qwt_src_dir}/qwt_plot_seriesitem.cpp"
        "${_qwt_src_dir}/qwt_plot_shapeitem.cpp"
        "${_qwt_src_dir}/qwt_plot_vectorfield.cpp"
        "${_qwt_src_dir}/qwt_plot_marker.cpp"
        "${_qwt_src_dir}/qwt_plot_textlabel.cpp"
        "${_qwt_src_dir}/qwt_plot_layout.cpp"
        "${_qwt_src_dir}/qwt_plot_abstract_canvas.cpp"
        "${_qwt_src_dir}/qwt_plot_canvas.cpp"
        "${_qwt_src_dir}/qwt_plot_panner.cpp"
        "${_qwt_src_dir}/qwt_plot_rasteritem.cpp"
        "${_qwt_src_dir}/qwt_plot_picker.cpp"
        "${_qwt_src_dir}/qwt_plot_zoomer.cpp"
        "${_qwt_src_dir}/qwt_plot_magnifier.cpp"
        "${_qwt_src_dir}/qwt_plot_rescaler.cpp"
        "${_qwt_src_dir}/qwt_point_mapper.cpp"
        "${_qwt_src_dir}/qwt_raster_data.cpp"
        "${_qwt_src_dir}/qwt_matrix_raster_data.cpp"
        "${_qwt_src_dir}/qwt_vectorfield_symbol.cpp"
        "${_qwt_src_dir}/qwt_sampling_thread.cpp"
        "${_qwt_src_dir}/qwt_series_data.cpp"
        "${_qwt_src_dir}/qwt_point_data.cpp"
        "${_qwt_src_dir}/qwt_scale_widget.cpp"
    )

    if(QWT_ENABLE_OPENGL)
        list(APPEND QWT_HEADERS
            "${_qwt_src_dir}/qwt_plot_opengl_canvas.h"
        )
        list(APPEND QWT_SOURCES
            "${_qwt_src_dir}/qwt_plot_opengl_canvas.cpp"
        )
    endif()

    if(QWT_ENABLE_SVG)
        list(APPEND QWT_HEADERS
            "${_qwt_src_dir}/qwt_plot_svgitem.h"
        )
        list(APPEND QWT_SOURCES
            "${_qwt_src_dir}/qwt_plot_svgitem.cpp"
        )
    endif()

    if(QWT_ENABLE_POLAR)
        list(APPEND QWT_HEADERS
            "${_qwt_src_dir}/qwt_polar.h"
            "${_qwt_src_dir}/qwt_polar_canvas.h"
            "${_qwt_src_dir}/qwt_polar_curve.h"
            "${_qwt_src_dir}/qwt_polar_fitter.h"
            "${_qwt_src_dir}/qwt_polar_grid.h"
            "${_qwt_src_dir}/qwt_polar_itemdict.h"
            "${_qwt_src_dir}/qwt_polar_item.h"
            "${_qwt_src_dir}/qwt_polar_layout.h"
            "${_qwt_src_dir}/qwt_polar_magnifier.h"
            "${_qwt_src_dir}/qwt_polar_marker.h"
            "${_qwt_src_dir}/qwt_polar_panner.h"
            "${_qwt_src_dir}/qwt_polar_picker.h"
            "${_qwt_src_dir}/qwt_polar_plot.h"
            "${_qwt_src_dir}/qwt_polar_renderer.h"
            "${_qwt_src_dir}/qwt_polar_spectrogram.h"
        )
        list(APPEND QWT_SOURCES
            "${_qwt_src_dir}/qwt_polar_canvas.cpp"
            "${_qwt_src_dir}/qwt_polar_curve.cpp"
            "${_qwt_src_dir}/qwt_polar_fitter.cpp"
            "${_qwt_src_dir}/qwt_polar_grid.cpp"
            "${_qwt_src_dir}/qwt_polar_item.cpp"
            "${_qwt_src_dir}/qwt_polar_itemdict.cpp"
            "${_qwt_src_dir}/qwt_polar_layout.cpp"
            "${_qwt_src_dir}/qwt_polar_magnifier.cpp"
            "${_qwt_src_dir}/qwt_polar_marker.cpp"
            "${_qwt_src_dir}/qwt_polar_panner.cpp"
            "${_qwt_src_dir}/qwt_polar_picker.cpp"
            "${_qwt_src_dir}/qwt_polar_plot.cpp"
            "${_qwt_src_dir}/qwt_polar_renderer.cpp"
            "${_qwt_src_dir}/qwt_polar_spectrogram.cpp"
        )
    endif()
endif()

if(QWT_ENABLE_WIDGETS)
    list(APPEND QWT_HEADERS
        "${_qwt_src_dir}/qwt_abstract_slider.h"
        "${_qwt_src_dir}/qwt_abstract_scale.h"
        "${_qwt_src_dir}/qwt_arrow_button.h"
        "${_qwt_src_dir}/qwt_analog_clock.h"
        "${_qwt_src_dir}/qwt_compass.h"
        "${_qwt_src_dir}/qwt_compass_rose.h"
        "${_qwt_src_dir}/qwt_counter.h"
        "${_qwt_src_dir}/qwt_dial.h"
        "${_qwt_src_dir}/qwt_dial_needle.h"
        "${_qwt_src_dir}/qwt_knob.h"
        "${_qwt_src_dir}/qwt_slider.h"
        "${_qwt_src_dir}/qwt_thermo.h"
        "${_qwt_src_dir}/qwt_wheel.h"
    )
    list(APPEND QWT_SOURCES
        "${_qwt_src_dir}/qwt_abstract_slider.cpp"
        "${_qwt_src_dir}/qwt_abstract_scale.cpp"
        "${_qwt_src_dir}/qwt_arrow_button.cpp"
        "${_qwt_src_dir}/qwt_analog_clock.cpp"
        "${_qwt_src_dir}/qwt_compass.cpp"
        "${_qwt_src_dir}/qwt_compass_rose.cpp"
        "${_qwt_src_dir}/qwt_counter.cpp"
        "${_qwt_src_dir}/qwt_dial.cpp"
        "${_qwt_src_dir}/qwt_dial_needle.cpp"
        "${_qwt_src_dir}/qwt_knob.cpp"
        "${_qwt_src_dir}/qwt_slider.cpp"
        "${_qwt_src_dir}/qwt_thermo.cpp"
        "${_qwt_src_dir}/qwt_wheel.cpp"
    )
endif()

include(${PROJECT_SOURCE_DIR}/cmake/QwtClassIncludes.cmake)

# The Designer plugin builds the library sources directly in its
# self-contained variant, and the root installs the forwarding headers.
set(QWT_HEADERS "${QWT_HEADERS}" PARENT_SCOPE)
set(QWT_PRIVATE_HEADERS "${QWT_PRIVATE_HEADERS}" PARENT_SCOPE)
set(QWT_SOURCES "${QWT_SOURCES}" PARENT_SCOPE)
set(QWT_CLASS_HEADERS "${QWT_CLASS_HEADERS}" PARENT_SCOPE)

qwt_add_library(qwt
    SOURCES ${QWT_SOURCES}
    HEADERS ${QWT_HEADERS}
    PRIVATE_HEADERS ${QWT_PRIVATE_HEADERS}
    LIBRARIES ${QWT_QT_LIBRARIES}
)

qwt_generate_export_header(qwt _qwt_export_header)

target_include_directories(qwt PRIVATE
    "${CMAKE_CURRENT_BINARY_DIR}"
)

if(NOT QWT_ENABLE_SVG)
    target_compile_definitions(qwt PUBLIC QWT_NO_SVG)
endif()

if(NOT QWT_ENABLE_OPENGL)
    target_compile_definitions(qwt PUBLIC QWT_NO_OPENGL)
endif()

qwt_install_library(qwt "${_qwt_export_header}")
