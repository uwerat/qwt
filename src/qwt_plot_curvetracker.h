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
#include "qwt_picker.h"
#include "qwt_axis_id.h"

class QwtPlot;
class QwtPlotItem;
class QwtGraphic;
class QwtText;

class QBrush;
class QPen;

class QWT_EXPORT QwtPlotItemTracker : public QwtPicker
{
    Q_OBJECT

    Q_PROPERTY( double borderRadius READ borderRadius WRITE setBorderRadius )
    Q_PROPERTY( QPen borderPen READ borderPen WRITE setBorderPen )
    Q_PROPERTY( QBrush backgroundBrush READ backgroundBrush WRITE setBackgroundBrush )

  public:
    explicit QwtPlotItemTracker( QWidget* );
    virtual ~QwtPlotItemTracker();

    QwtPlot* plot();
    const QwtPlot* plot() const;

    QWidget* canvas();
    const QWidget* canvas() const;

    void setMaxColumns( uint numColums );
    uint maxColumns() const;

    void setBorderRadius( double );
    double borderRadius() const;

    void setBorderPen( const QPen& );
    QPen borderPen() const;

    void setBackgroundBrush( const QBrush& );
    QBrush backgroundBrush() const;

    void setTitleFont( const QFont& );
    QFont titleFont() const;

#if 1
    virtual QwtText titleAt( const QPoint& ) const;
#endif

    virtual QRegion trackerMask() const QWT_OVERRIDE;
    virtual QwtText trackerText( const QPoint& ) const QWT_OVERRIDE;

    virtual void drawTracker( QPainter* ) const QWT_OVERRIDE;

    virtual int heightForWidth(
        const QwtGraphic&, const QwtText&, int width ) const;

    virtual QSize minimumSize( const QwtGraphic&, const QwtText& ) const;

    virtual QwtText infoAt( const QwtPlotItem*, const QPointF& ) const = 0;

  protected:
    virtual void drawCell( QPainter*,
        const QwtGraphic&, const QwtText&, const QRect& ) const;

  private:
    class PrivateData;
    PrivateData* m_data;
};

class QWT_EXPORT QwtPlotCurveTracker : public QwtPlotItemTracker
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
