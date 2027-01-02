/******************************************************************************
 * Qwt Widget Library
 * Copyright (C) 1997   Josef Wilgen
 * Copyright (C) 2002   Uwe Rathmann
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the Qwt License, Version 1.0
 *****************************************************************************/

#ifndef QWT_SAMPLES_H
#define QWT_SAMPLES_H

#include "qwt_global.h"
#include "qwt_interval.h"

#include <qvector.h>
#include <qrect.h>
#include <qmetatype.h>
#include <qobjectdefs.h>

//! \brief A sample of the types (x1-x2, y) or (x, y1-y2)
class QWT_EXPORT QwtIntervalSample
{
    Q_GADGET

    Q_PROPERTY( double value MEMBER value )
    Q_PROPERTY( QwtInterval interval MEMBER interval )

  public:
    constexpr QwtIntervalSample() noexcept;
    constexpr QwtIntervalSample( double, const QwtInterval& ) noexcept;
    constexpr QwtIntervalSample( double value, double min, double max ) noexcept;

    constexpr bool operator==( const QwtIntervalSample& ) const noexcept;
    constexpr bool operator!=( const QwtIntervalSample& ) const noexcept;

    //! Value
    double value;

    //! Interval
    QwtInterval interval;
};

/*!
   Constructor
   The value is set to 0.0, the interval is invalid
 */
constexpr QwtIntervalSample::QwtIntervalSample() noexcept
    : value( 0.0 )
{
}

//! Constructor
constexpr QwtIntervalSample::QwtIntervalSample( double v, const QwtInterval& intv ) noexcept
    : value( v )
    , interval( intv )
{
}

//! Constructor
constexpr QwtIntervalSample::QwtIntervalSample( double v, double min, double max ) noexcept
    : value( v )
    , interval( min, max )
{
}

//! Compare operator
constexpr bool QwtIntervalSample::operator==( const QwtIntervalSample& other ) const noexcept
{
    return value == other.value && interval == other.interval;
}

//! Compare operator
constexpr bool QwtIntervalSample::operator!=( const QwtIntervalSample& other ) const noexcept
{
    return !( *this == other );
}

//! \brief A sample of the types (x1...xn, y) or (x, y1..yn)
class QWT_EXPORT QwtSetSample
{
    Q_GADGET

    Q_PROPERTY( double value MEMBER value )
    Q_PROPERTY( QVector< double > set MEMBER set )

  public:
    inline QwtSetSample();
    inline explicit QwtSetSample( double, const QVector< double >& = QVector< double >( ) );

    inline bool operator==( const QwtSetSample& other ) const;
    inline bool operator!=( const QwtSetSample& other ) const;

    inline double added() const;

    //! value
    double value;

    //! Vector of values associated to value
    QVector< double > set;
};

/*!
   Constructor
   The value is set to 0.0
 */
inline QwtSetSample::QwtSetSample()
    : value( 0.0 )
{
}

/*!
   Constructor

   \param v Value
   \param s Set of values
 */
inline QwtSetSample::QwtSetSample( double v, const QVector< double >& s )
    : value( v )
    , set( s )
{
}

//! Compare operator
inline bool QwtSetSample::operator==( const QwtSetSample& other ) const
{
    return value == other.value && set == other.set;
}

//! Compare operator
inline bool QwtSetSample::operator!=( const QwtSetSample& other ) const
{
    return !( *this == other );
}

//! \return All values of the set added
inline double QwtSetSample::added() const
{
    double y = 0.0;
    for ( const auto v : set )
        y += v;

    return y;
}

/*!
   \brief Open-High-Low-Close sample used in financial charts

   In financial charts the movement of a price in a time interval is often
   represented by the opening/closing prices and the lowest/highest prices
   in this interval.

   \sa QwtTradingChartData
 */
class QWT_EXPORT QwtOHLCSample
{
    Q_GADGET

    Q_PROPERTY( double time MEMBER time )
    Q_PROPERTY( double open MEMBER open )
    Q_PROPERTY( double high MEMBER high )
    Q_PROPERTY( double low MEMBER low )
    Q_PROPERTY( double close MEMBER close )
    Q_PROPERTY( bool isValid READ isValid )

  public:
    constexpr QwtOHLCSample( double time = 0.0,
        double open = 0.0, double high = 0.0,
        double low = 0.0, double close = 0.0 ) noexcept;

    constexpr QwtInterval boundingInterval() const noexcept;

    constexpr bool isValid() const noexcept;

    /*!
       Time of the sample, usually a number representing
       a specific interval - like a day.
     */
    double time;

    //! Opening price
    double open;

    //! Highest price
    double high;

    //! Lowest price
    double low;

    //! Closing price
    double close;
};

/*!
   Constructor

   \param t Time value
   \param o Open value
   \param h High value
   \param l Low value
   \param c Close value
 */
constexpr QwtOHLCSample::QwtOHLCSample(
        double t, double o, double h, double l, double c ) noexcept
    : time( t )
    , open( o )
    , high( h )
    , low( l )
    , close( c )
{
}

/*!
   \brief Check if a sample is valid

   A sample is valid, when all of the following checks are true:

   - low <= high
   - low <= open <= high
   - low <= close <= high

   \return True, when the sample is valid
 */
constexpr bool QwtOHLCSample::isValid() const noexcept
{
    return ( low <= high )
           && ( open >= low )
           && ( open <= high )
           && ( close >= low )
           && ( close <= high );
}

/*!
   \brief Calculate the bounding interval of the OHLC values

   For valid samples the limits of this interval are always low/high.

   \return Bounding interval
   \sa isValid()
 */
constexpr QwtInterval QwtOHLCSample::boundingInterval() const noexcept
{
    return QwtInterval(
        qMin( qMin( qMin( open, high ), low ), close ),
        qMax( qMax( qMax( open, high ), low ), close ) );
}

/*!
   \brief Sample used in vector fields

   A vector field sample is a position and a vector - usually
   representing some direction and magnitude - attached to this position.

   \sa QwtVectorFieldData
 */
class QWT_EXPORT QwtVectorFieldSample
{
    Q_GADGET

    Q_PROPERTY( double x MEMBER x )
    Q_PROPERTY( double y MEMBER y )
    Q_PROPERTY( double vx MEMBER vx )
    Q_PROPERTY( double vy MEMBER vy )
    Q_PROPERTY( QPointF pos READ pos )
    Q_PROPERTY( bool null READ isNull )

  public:
    constexpr QwtVectorFieldSample( double x = 0.0, double y = 0.0,
        double vx = 0.0, double vy = 0.0 ) noexcept;

    constexpr QwtVectorFieldSample( const QPointF& pos,
        double vx = 0.0, double vy = 0.0 ) noexcept;

    constexpr QPointF pos() const noexcept;

    constexpr bool isNull() const noexcept;

    //! x coordinate of the position
    double x;

    //! y coordinate of the position
    double y;

    //! x coordinate of the vector
    double vx;

    //! y coordinate of the vector
    double vy;
};

/*!
   \brief Constructor

   \param posX x coordinate of the position
   \param posY y coordinate of the position
   \param vectorX x coordinate of the vector
   \param vectorY y coordinate of the vector
 */
constexpr QwtVectorFieldSample::QwtVectorFieldSample(
        double posX, double posY, double vectorX, double vectorY ) noexcept
    : x( posX )
    , y( posY )
    , vx( vectorX )
    , vy( vectorY )
{
}

/*!
   \brief Constructor

   \param pos Position
   \param vectorX x coordinate of the vector
   \param vectorY y coordinate of the vector
 */
constexpr QwtVectorFieldSample::QwtVectorFieldSample(
        const QPointF& pos, double vectorX, double vectorY ) noexcept
    : x( pos.x() )
    , y( pos.y() )
    , vx( vectorX )
    , vy( vectorY )
{
}

//! \return x/y coordinates as QPointF
constexpr QPointF QwtVectorFieldSample::pos() const noexcept
{
    return QPointF( x, y );
}

//! \return true, if vx and vy are 0
constexpr bool QwtVectorFieldSample::isNull() const noexcept
{
    return ( vx == 0.0 ) && ( vy == 0.0 );
}

Q_DECLARE_METATYPE( QwtIntervalSample )
QT_BEGIN_NAMESPACE
Q_DECLARE_TYPEINFO( QwtIntervalSample, Q_PRIMITIVE_TYPE );
QT_END_NAMESPACE

Q_DECLARE_METATYPE( QwtOHLCSample )
QT_BEGIN_NAMESPACE
Q_DECLARE_TYPEINFO( QwtOHLCSample, Q_PRIMITIVE_TYPE );
QT_END_NAMESPACE

Q_DECLARE_METATYPE( QwtSetSample )
QT_BEGIN_NAMESPACE
Q_DECLARE_TYPEINFO( QwtSetSample, Q_RELOCATABLE_TYPE );
QT_END_NAMESPACE

Q_DECLARE_METATYPE( QwtVectorFieldSample )
QT_BEGIN_NAMESPACE
Q_DECLARE_TYPEINFO( QwtVectorFieldSample, Q_PRIMITIVE_TYPE );
QT_END_NAMESPACE

#endif
