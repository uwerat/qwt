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
#include "qwt_abstract_seriesitem.h"
#include "qwt_series_data.h"

#include <qstring.h>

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
