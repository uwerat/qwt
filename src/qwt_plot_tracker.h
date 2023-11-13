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
#include "qwt_picker.h"
#include "qwt_axis_id.h"
#include <qsize.h>

class QwtPlot;
class QwtPlotItem;
class QwtGraphic;
class QwtText;

class QBrush;
class QPen;

class QWT_EXPORT QwtPlotTracker : public QwtPicker
{
    Q_OBJECT

    Q_PROPERTY( double borderRadius READ borderRadius WRITE setBorderRadius )
    Q_PROPERTY( QPen borderPen READ borderPen WRITE setBorderPen )
    Q_PROPERTY( QBrush backgroundBrush READ backgroundBrush WRITE setBackgroundBrush )

    Q_PROPERTY( QPen titlePen READ titlePen WRITE setTitlePen )
    Q_PROPERTY( QFont titleFont READ titleFont WRITE setTitleFont )

  public:
    explicit QwtPlotTracker( QWidget* );
    virtual ~QwtPlotTracker();

    QwtPlot* plot();
    const QwtPlot* plot() const;

    QWidget* canvas();
    const QWidget* canvas() const;

    void setBorderRadius( double );
    double borderRadius() const;

    void setBorderPen( const QPen& );
    QPen borderPen() const;

    void setBackgroundBrush( const QBrush& );
    QBrush backgroundBrush() const;

    void setTitlePen( const QPen& );
    QPen titlePen() const;

    void setTitleFont( const QFont& );
    QFont titleFont() const;

    void setMaxColumns( uint numColums );
    uint maxColumns() const;

#if 1
    virtual QwtText titleAt( const QPoint& ) const;
#endif

    void updateDisplay() QWT_OVERRIDE;

    virtual QRect trackerRect( const QFont& ) const QWT_OVERRIDE;

    virtual void drawTracker( QPainter* ) const QWT_OVERRIDE;

    virtual QSize cellSizeHint( const QwtGraphic&,
        const QwtText&, const QSize& constraint = QSize()  ) const;

    virtual QwtText infoAt( const QwtPlotItem*, const QPointF& ) const = 0;

  protected:
    virtual void drawCell( QPainter*,
        const QwtGraphic&, const QwtText&, const QRect& ) const;

  private:
    virtual QwtText trackerText( const QPoint& ) const QWT_OVERRIDE QWT_FINAL;

    class PrivateData;
    PrivateData* m_data;
};

#endif
