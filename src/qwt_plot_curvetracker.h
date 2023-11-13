/******************************************************************************
 * Qwt Widget Library
 * Copyright (C) 1997   Josef Wilgen
 * Copyright (C) 2002   Uwe Rathmann
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the Qwt License, Version 1.0
 *****************************************************************************/

#ifndef QWT_PLOT_CURVE_TRACKER_H
#define QWT_PLOT_CURVE_TRACKER_H

#include "qwt_global.h"
#include "qwt_plot_tracker.h"
#include "qwt_axis_id.h"

class QWT_EXPORT QwtPlotCurveTracker : public QwtPlotTracker
{
    Q_OBJECT

  public:
    enum InfoMode // find a better name TODO ...
    {
        ClosestPoint,
        InterpolatedX,
        InterpolatedY
    };

    explicit QwtPlotCurveTracker( QWidget* );
    virtual ~QwtPlotCurveTracker();

    void setInfoMode( InfoMode );
    InfoMode infoMode() const;

    QwtText titleAt( const QPoint& ) const QWT_OVERRIDE;

    virtual QwtText infoAt( const QwtPlotItem*, const QPointF& ) const QWT_OVERRIDE;
    virtual QString valueText( QwtAxisId, double value ) const;

  private:
    class PrivateData;
    PrivateData* m_data;
};

#endif
