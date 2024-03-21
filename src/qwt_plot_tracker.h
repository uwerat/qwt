/******************************************************************************
 * Qwt Widget Library
 * Copyright (C) 1997   Josef Wilgen
 * Copyright (C) 2002   Uwe Rathmann
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the Qwt License, Version 1.0
 *****************************************************************************/

#ifndef QWT_PLOT_TRACKER_H
#define QWT_PLOT_TRACKER_H

#include "qwt_global.h"
#include "qwt_tracker.h"
#include <qsize.h>

class QwtPlot;
class QwtPlotItem;
class QwtGraphic;
class QwtText;

class QBrush;
class QPen;

class QWT_EXPORT QwtPlotTracker : public QwtTracker
{
    Q_OBJECT

    Q_PROPERTY( double borderRadius READ borderRadius WRITE setBorderRadius )
    Q_PROPERTY( QPen borderPen READ borderPen WRITE setBorderPen )
    Q_PROPERTY( QBrush backgroundBrush READ backgroundBrush WRITE setBackgroundBrush )

    Q_PROPERTY( QColor titleColor READ titleColor WRITE setTitleColor )
    Q_PROPERTY( QFont titleFont READ titleFont WRITE setTitleFont )

    Q_PROPERTY( QColor textColor READ textColor WRITE setTextColor )
    Q_PROPERTY( QFont textFont READ textFont WRITE setTextFont )

  public:
    explicit QwtPlotTracker( QWidget* );
    virtual ~QwtPlotTracker();

    QwtPlot* plot();
    const QwtPlot* plot() const;

    QWidget* canvas();
    const QWidget* canvas() const;

    void setTitleColor( const QColor& );
    QColor titleColor() const;

    void setTitleFont( const QFont& );
    QFont titleFont() const;

    void setTextColor( const QColor& );
    QColor textColor() const;

    void setTextFont( const QFont& );
    QFont textFont() const;

    void setMaxColumns( uint numColums );
    uint maxColumns() const;

    virtual QwtText titleAt( const QPoint& ) const;
    virtual QwtText infoAt( const QwtPlotItem*, const QPointF& ) const = 0;

  private:
    class PrivateData;
    PrivateData* m_data;
};

#endif
