/******************************************************************************
 * Qwt Widget Library
 * Copyright (C) 1997   Josef Wilgen
 * Copyright (C) 2002   Uwe Rathmann
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the Qwt License, Version 1.0
 *****************************************************************************/

#ifndef QWT_PLOT_SERIES_ITEM_H
#define QWT_PLOT_SERIES_ITEM_H

#include "qwt_global.h"
#include "qwt_plot_item.h"
#include "qwt_qt_compat.h"
#include "qwt_scale_div.h"
#include "qwt_series_data.h"

#include <qrect.h>

/*!
   \brief Base class for plot items representing a series of samples
 */
template< typename T >
class QwtPlotSeriesItem : public QwtPlotItem
{
  public:
    QwtPlotSeriesItem();
    explicit QwtPlotSeriesItem( const QwtText& title );

    ~QwtPlotSeriesItem() override;

    void setOrientation( Qt::Orientation );
    Qt::Orientation orientation() const;

    void draw( QPainter*, const QwtScaleMap& xMap, const QwtScaleMap& yMap,
        const QRectF& canvasRect ) const override;

    virtual void drawSeries( QPainter* painter,
        const QwtScaleMap& xMap, const QwtScaleMap& yMap,
        const QRectF& canvasRect, qwtsizetype from, qwtsizetype to ) const = 0;

    QRectF boundingRect() const override;

    void updateScaleDiv( const QwtScaleDiv&, const QwtScaleDiv& ) override;

    void setData( QwtSeriesData< T >* series );
    QwtSeriesData< T >* data();
    const QwtSeriesData< T >* data() const;

    T sample( qwtsizetype index ) const;
    virtual qwtsizetype dataSize() const;
    virtual QRectF dataRect() const;
    virtual void setRectOfInterest( const QRectF& rect );

    QwtSeriesData< T >* swapData( QwtSeriesData< T >* series );

  protected:
    virtual void dataChanged();

  private:
    Qt::Orientation m_orientation = Qt::Vertical;
    QwtSeriesData< T >* m_series = nullptr;
};

template< typename T >
QwtPlotSeriesItem< T >::QwtPlotSeriesItem()
    : QwtPlotItem()
{
    setItemInterest( QwtPlotItem::ScaleInterest, true );
}

template< typename T >
QwtPlotSeriesItem< T >::QwtPlotSeriesItem( const QwtText& title )
    : QwtPlotItem( title )
{
    setItemInterest( QwtPlotItem::ScaleInterest, true );
}

template< typename T >
QwtPlotSeriesItem< T >::~QwtPlotSeriesItem()
{
    delete m_series;
}

template< typename T >
void QwtPlotSeriesItem< T >::setOrientation( Qt::Orientation orientation )
{
    if ( m_orientation != orientation )
    {
        m_orientation = orientation;
        legendChanged();
        itemChanged();
    }
}

template< typename T >
Qt::Orientation QwtPlotSeriesItem< T >::orientation() const
{
    return m_orientation;
}

template< typename T >
void QwtPlotSeriesItem< T >::draw( QPainter* painter,
    const QwtScaleMap& xMap, const QwtScaleMap& yMap,
    const QRectF& canvasRect ) const
{
    drawSeries( painter, xMap, yMap, canvasRect, 0, -1 );
}

template< typename T >
QRectF QwtPlotSeriesItem< T >::boundingRect() const
{
    return dataRect();
}

template< typename T >
void QwtPlotSeriesItem< T >::updateScaleDiv(
    const QwtScaleDiv& xScaleDiv, const QwtScaleDiv& yScaleDiv )
{
    const QRectF rect(
        xScaleDiv.lowerBound(), yScaleDiv.lowerBound(),
        xScaleDiv.range(), yScaleDiv.range() );

    setRectOfInterest( rect );
}

template< typename T >
void QwtPlotSeriesItem< T >::setData( QwtSeriesData< T >* series )
{
    if ( m_series != series )
    {
        delete m_series;
        m_series = series;
        dataChanged();
    }
}

template< typename T >
inline QwtSeriesData< T >* QwtPlotSeriesItem< T >::data()
{
    return m_series;
}

template< typename T >
inline const QwtSeriesData< T >* QwtPlotSeriesItem< T >::data() const
{
    return m_series;
}

template< typename T >
inline T QwtPlotSeriesItem< T >::sample( qwtsizetype index ) const
{
    return m_series ? m_series->sample( index ) : T();
}

template< typename T >
qwtsizetype QwtPlotSeriesItem< T >::dataSize() const
{
    return m_series ? m_series->size() : 0;
}

template< typename T >
QRectF QwtPlotSeriesItem< T >::dataRect() const
{
    if ( m_series == nullptr )
        return QRectF( 1.0, 1.0, -2.0, -2.0 );

    return m_series->boundingRect();
}

template< typename T >
void QwtPlotSeriesItem< T >::setRectOfInterest( const QRectF& rect )
{
    if ( m_series )
        m_series->setRectOfInterest( rect );
}

template< typename T >
QwtSeriesData< T >* QwtPlotSeriesItem< T >::swapData( QwtSeriesData< T >* series )
{
    QwtSeriesData< T >* swappedSeries = m_series;

    if ( m_series != series )
    {
        m_series = series;
        dataChanged();
    }

    return swappedSeries;
}

template< typename T >
void QwtPlotSeriesItem< T >::dataChanged()
{
    itemChanged();
}

template< typename T >
using QwtSeriesItem = QwtPlotSeriesItem< T >;

#endif
