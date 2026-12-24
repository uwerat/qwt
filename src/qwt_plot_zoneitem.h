/******************************************************************************
 * Qwt Widget Library
 * Copyright (C) 1997   Josef Wilgen
 * Copyright (C) 2002   Uwe Rathmann
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the Qwt License, Version 1.0
 *****************************************************************************/

#ifndef QWT_PLOT_ZONE_ITEM_H
#define QWT_PLOT_ZONE_ITEM_H

#include "qwt_global.h"
#include "qwt_plot_item.h"

#include <qnamespace.h>
#include <memory>

class QwtInterval;
class QPen;
class QBrush;

/*!
   \brief A plot item, which displays a zone

   A horizontal zone highlights an interval of the y axis - a vertical
   zone an interval of the x axis - and is unbounded in the opposite direction.
   It is filled with a brush and its border lines are optionally displayed with a pen.

   \note For displaying an area that is bounded for x and y coordinates
        use QwtPlotShapeItem
 */

class QWT_EXPORT QwtPlotZoneItem :
    public QwtPlotItem
{
    Q_OBJECT

    Q_PROPERTY( Qt::Orientation orientation READ orientation WRITE setOrientation )
    Q_PROPERTY( QwtInterval interval READ interval WRITE setInterval )
    Q_PROPERTY( QPen pen READ pen WRITE setPen )
    Q_PROPERTY( QBrush brush READ brush WRITE setBrush )

    using Inherited = QwtPlotItem;

  public:
    explicit QwtPlotZoneItem();
    ~QwtPlotZoneItem() override;

    void setOrientation( Qt::Orientation );
    Qt::Orientation orientation() const;

    void setInterval( double min, double max );
    void setInterval( const QwtInterval& );
    QwtInterval interval() const;

    /*!
       See \ref qwt_changes_640_cosmetic_pen "the explanation" for details.
     */
#ifdef QWT_PEN_OVERLOAD_ERRORS
    void setPen( const QColor& ) = delete;
#endif
    void setPen( const QPen& );
    const QPen& pen() const;

    void setBrush( const QBrush& );
    const QBrush& brush() const;

    void draw( QPainter*, const QwtScaleMap&, const QwtScaleMap&,
        const QRectF& canvasRect ) const override;

    QRectF boundingRect() const override;

  private:
    class PrivateData;
    std::unique_ptr< PrivateData > m_data;
};

#endif
