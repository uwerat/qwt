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

   \tparam T Sample type
 */
template< typename T >
class QwtPlotSeriesItem : public QwtPlotItem
{
  public:
    /*!
       Constructor

       The item contains no series.
     */
    QwtPlotSeriesItem();

    /*!
       Constructor

       \param title Title of the plot item
     */
    explicit QwtPlotSeriesItem( const QwtText& title );

    //! Destructor
    ~QwtPlotSeriesItem() override;

    /*!
       Set the orientation of the item.

       The orientation() might be used in a specific way by a plot item.
       For example, QwtPlotCurve uses it to identify how to display the curve
       in QwtPlotCurve::Steps or QwtPlotCurve::Sticks style.

       \param orientation Orientation
       \sa orientation()
     */
    void setOrientation( Qt::Orientation orientation );

    /*!
       \return Orientation of the plot item
       \sa setOrientation()
     */
    Qt::Orientation orientation() const;

    /*!
       \brief Draw the complete series

       \param painter Painter
       \param xMap Maps x-values into pixel coordinates.
       \param yMap Maps y-values into pixel coordinates.
       \param canvasRect Contents rectangle of the canvas
     */
    void draw( QPainter* painter, const QwtScaleMap& xMap,
        const QwtScaleMap& yMap, const QRectF& canvasRect ) const override;

    /*!
       Draw a subset of the samples

       \param painter Painter
       \param xMap Maps x-values into pixel coordinates.
       \param yMap Maps y-values into pixel coordinates.
       \param canvasRect Contents rectangle of the canvas
       \param from Index of the first sample to be painted
       \param to Index of the last sample to be painted. If to < 0 the
             series will be painted to its last sample.
     */
    virtual void drawSeries( QPainter* painter,
        const QwtScaleMap& xMap, const QwtScaleMap& yMap,
        const QRectF& canvasRect, qwtsizetype from, qwtsizetype to ) const = 0;

    /*!
       \return Bounding rectangle of the series
       \sa dataRect()
     */
    QRectF boundingRect() const override;

    /*!
       Set the rectangle of interest for the series data from the scale
       divisions.

       \param xScaleDiv Scale division of the x axis
       \param yScaleDiv Scale division of the y axis
       \sa setRectOfInterest()
     */
    void updateScaleDiv( const QwtScaleDiv& xScaleDiv,
        const QwtScaleDiv& yScaleDiv ) override;

    /*!
       Assign a series of samples

       \param series Data
       \warning The item takes ownership of the data object, deleting it
                when it is no longer used.
     */
    void setData( QwtSeriesData< T >* series );

    //! \return The series data
    QwtSeriesData< T >* data();

    //! \return The series data
    const QwtSeriesData< T >* data() const;

    /*!
       \param index Index
       \return Sample at index

       \note The index must be in the range [0, dataSize()).
             No range checking might be performed.
     */
    T sample( qwtsizetype index ) const;

    /*!
       \return Number of samples in the series
       \sa setData(), QwtSeriesData<T>::size()
     */
    virtual qwtsizetype dataSize() const;

    /*!
       \return Bounding rectangle of the series, or an invalid rectangle
               when no series is stored
       \sa QwtSeriesData<T>::boundingRect()
     */
    virtual QRectF dataRect() const;

    /*!
       Set the rectangle of interest for the series

       \param rect Rectangle of interest
       \sa QwtSeriesData<T>::setRectOfInterest()
     */
    virtual void setRectOfInterest( const QRectF& rect );

    /*!
       Replace a series without deleting the previous one

       \param series New series
       \return Previously assigned series
     */
    QwtSeriesData< T >* swapData( QwtSeriesData< T >* series );

  protected:
    //! Indicates that the series has changed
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
