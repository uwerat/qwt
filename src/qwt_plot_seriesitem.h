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
#include "qwt_series_data.h"

#include <qstring.h>
#include <memory>

class QwtScaleDiv;

/*!
   \brief Base class for plot items representing a series of samples
 */
class QWT_EXPORT QwtAbstractSeriesItem : public QwtPlotItem
{
  public:
    explicit QwtAbstractSeriesItem( const QString& title = QString() );
    explicit QwtAbstractSeriesItem( const QwtText& title );

    ~QwtAbstractSeriesItem() override;

    void setOrientation( Qt::Orientation );
    Qt::Orientation orientation() const;

    void draw( QPainter*, const QwtScaleMap& xMap, const QwtScaleMap& yMap,
        const QRectF& canvasRect ) const override;

    /*!
       Draw a subset of the samples

       \param painter Painter
       \param xMap Maps x-values into pixel coordinates.
       \param yMap Maps y-values into pixel coordinates.
       \param canvasRect Contents rectangle of the canvas
       \param from Index of the first point to be painted
       \param to Index of the last point to be painted. If to < 0 the
             curve will be painted to its last point.
     */
    virtual void drawSeries( QPainter* painter,
        const QwtScaleMap& xMap, const QwtScaleMap& yMap,
        const QRectF& canvasRect, qwtsizetype from, qwtsizetype to ) const = 0;

    QRectF boundingRect() const override;

    void updateScaleDiv( const QwtScaleDiv&, const QwtScaleDiv& ) override;

  protected:
    virtual void dataChanged();
    virtual void setRectOfInterest( const QRectF& ) = 0;
    virtual QRectF dataRect() const = 0;
    virtual qwtsizetype dataSize() const = 0;

  private:
    class PrivateData;
    std::unique_ptr< PrivateData > m_data;
};

/*!
   \brief Template base class for plot items representing a series of samples
 */
template< typename T >
class QWT_EXPORT QwtPlotSeriesItem : public QwtAbstractSeriesItem
{
  public:
    explicit QwtPlotSeriesItem( const QString& title = QString() );
    explicit QwtPlotSeriesItem( const QwtText& title );

    ~QwtPlotSeriesItem() override;

    void setData( QwtSeriesData< T >* series );
    QwtSeriesData< T >* data();
    const QwtSeriesData< T >* data() const;

    T sample( qwtsizetype index ) const;
    qwtsizetype dataSize() const override;
    QRectF dataRect() const override;
    void setRectOfInterest( const QRectF& rect ) override;

    QwtSeriesData< T >* swapData( QwtSeriesData< T >* series );

  private:
    QwtSeriesData< T >* m_series = nullptr;
};

template< typename T >
QwtPlotSeriesItem< T >::QwtPlotSeriesItem( const QString& title )
    : QwtPlotSeriesItem< T >( QwtText( title ) )
{
}

template< typename T >
QwtPlotSeriesItem< T >::QwtPlotSeriesItem( const QwtText& title )
    : QwtAbstractSeriesItem( title )
{
}

template< typename T >
QwtPlotSeriesItem< T >::~QwtPlotSeriesItem()
{
    delete m_series;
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
    m_series = series;
    return swappedSeries;
}

template< typename T >
using QwtSeriesItem = QwtPlotSeriesItem< T >;

#endif
