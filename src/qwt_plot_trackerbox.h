/******************************************************************************
 * Qwt Widget Library
 * Copyright (C) 1997   Josef Wilgen
 * Copyright (C) 2002   Uwe Rathmann
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the Qwt License, Version 1.0
 *****************************************************************************/

#ifndef QWT_PLOT_TRACKER_BOX_H
#define QWT_PLOT_TRACKER_BOX_H

#include "qwt_global.h"
#include <qwidget.h>

class QwtPlotItem;
class QwtPlot;
class QwtText;

class QwtPlotTrackerBox : public QWidget
{
    Q_OBJECT

    Q_PROPERTY( double borderRadius READ borderRadius WRITE setBorderRadius )
    Q_PROPERTY( QPen borderPen READ borderPen WRITE setBorderPen )
    Q_PROPERTY( QBrush backgroundBrush READ backgroundBrush WRITE setBackgroundBrush )

  public:
    QwtPlotTrackerBox( QWidget* parent = NULL );
    virtual ~QwtPlotTrackerBox();

    void setBorderRadius( double );
    double borderRadius() const;

    void setBorderPen( const QPen& );
    QPen borderPen() const;

    void setBackgroundBrush( const QBrush& );
    QBrush backgroundBrush() const;

    void setMaxColumns( uint numColums );
    uint maxColumns() const;

    QwtPlot* plot();
    const QwtPlot* plot() const;

    QPoint trackerPosition() const;

  public Q_SLOTS:
    void updateBox( const QPoint& );

  protected:
    virtual void paintEvent( QPaintEvent* ) QWT_OVERRIDE;

    virtual QwtText titleAt( const QPoint& ) const = 0;
    virtual QwtText infoAt( const QwtPlotItem*, const QPointF& ) const = 0;

    virtual QWidget* updateCell( const QwtPlotItem*,
        const QPointF&, QWidget* ) const;

    virtual QList< QwtPlotItem* > trackedItems() const;

  private:
    void updateTitle();
    void updateItems();

    class PrivateData;
    PrivateData* m_data;
};

#endif
