/******************************************************************************
 * Qwt Widget Library
 * Copyright (C) 1997   Josef Wilgen
 * Copyright (C) 2002   Uwe Rathmann
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the Qwt License, Version 1.0
 *****************************************************************************/

#ifndef QWT_PLOT_CURVE_TRACKER_BOX_H
#define QWT_PLOT_CURVE_TRACKER_BOX_H

#include "qwt_global.h"
#include "qwt_plot_trackerbox.h"
#include "qwt_axis_id.h"

class QWT_EXPORT QwtPlotCurveTrackerBox : public QwtPlotTrackerBox
{
    Q_OBJECT

    Q_ENUMS( InterpolationMode )

    Q_PROPERTY( InterpolationMode InterpolationMode
        READ interpolationMode WRITE setInterpolationMode )

  public:
    enum InterpolationMode // find a better name TODO ...
    {
        ClosestPoint, // no interpolation

        Interpolated,
        InterpolatedX,
        InterpolatedY,
    };

    explicit QwtPlotCurveTrackerBox( QWidget* = NULL );
    virtual ~QwtPlotCurveTrackerBox();

    void setInterpolationMode( InterpolationMode );
    InterpolationMode interpolationMode() const;

    virtual QwtText titleAt( const QPoint& ) const QWT_OVERRIDE;
    virtual QwtText infoAt( const QwtPlotItem*, const QPointF& ) const QWT_OVERRIDE;

    virtual QString valueText( QwtAxisId, double value ) const;

  private:
    class PrivateData;
    PrivateData* m_data;
};

#endif
