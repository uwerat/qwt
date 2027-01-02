/******************************************************************************
 * Qwt Widget Library
 * Copyright (C) 1997   Josef Wilgen
 * Copyright (C) 2002   Uwe Rathmann
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the Qwt License, Version 1.0
 *****************************************************************************/

/*! \file */
#ifndef QWT_POINT_POLAR_H
#define QWT_POINT_POLAR_H

#include "qwt_global.h"
#include "qwt_math.h"
#include "qwt_math_utils.h"

#include <qpoint.h>
#include <qmetatype.h>
#include <qobjectdefs.h>
#include <qmath.h>

#include <cmath>

/*!
   \brief A point in polar coordinates

   In polar coordinates a point is determined by an angle and a distance.
   See http://en.wikipedia.org/wiki/Polar_coordinate_system
 */

class QWT_EXPORT QwtPointPolar
{
    Q_GADGET

    Q_PROPERTY( double azimuth READ azimuth WRITE setAzimuth )
    Q_PROPERTY( double radius READ radius WRITE setRadius )
    Q_PROPERTY( bool valid READ isValid )
    Q_PROPERTY( bool null READ isNull )

  public:
    constexpr QwtPointPolar() noexcept;
    constexpr QwtPointPolar( double azimuth, double radius ) noexcept;
    QwtPointPolar( const QPointF& ) noexcept;

    void setPoint( const QPointF& ) noexcept;
    QPointF toPoint() const noexcept;

    constexpr bool isValid() const noexcept;
    constexpr bool isNull() const noexcept;

    constexpr double radius() const noexcept;
    constexpr double azimuth() const noexcept;

    inline double& rRadius() noexcept;
    inline double& rAzimuth() noexcept;

    inline void setRadius( double ) noexcept;
    inline void setAzimuth( double ) noexcept;

    constexpr bool operator==( const QwtPointPolar& ) const noexcept;
    constexpr bool operator!=( const QwtPointPolar& ) const noexcept;

    QwtPointPolar normalized() const noexcept;

  private:
    double m_azimuth;
    double m_radius;
};

QT_BEGIN_NAMESPACE
Q_DECLARE_TYPEINFO( QwtPointPolar, Q_PRIMITIVE_TYPE );
QT_END_NAMESPACE
Q_DECLARE_METATYPE( QwtPointPolar )

#ifndef QT_NO_DEBUG_STREAM
QWT_EXPORT QDebug operator<<( QDebug, const QwtPointPolar& );
#endif

/*!
    Constructs a null point, with a radius and azimuth set to 0.0.
    \sa QPointF::isNull()
 */
constexpr QwtPointPolar::QwtPointPolar() noexcept
    : m_azimuth( 0.0 )
    , m_radius( 0.0 )
{
}

/*!
   Constructs a point with coordinates specified by radius and azimuth.

   \param azimuth Azimuth
   \param radius Radius
 */
constexpr QwtPointPolar::QwtPointPolar( double azimuth, double radius ) noexcept
    : m_azimuth( azimuth )
    , m_radius( radius )
{
}

//! Returns true if radius() >= 0.0
constexpr bool QwtPointPolar::isValid() const noexcept
{
    return m_radius >= 0.0;
}

//! Returns true if radius() >= 0.0
constexpr bool QwtPointPolar::isNull() const noexcept
{
    return m_radius == 0.0;
}

//! Returns the radius.
constexpr double QwtPointPolar::radius() const noexcept
{
    return m_radius;
}

//! Returns the azimuth.
constexpr double QwtPointPolar::azimuth() const noexcept
{
    return m_azimuth;
}

//! Returns the radius.
inline double& QwtPointPolar::rRadius() noexcept
{
    return m_radius;
}

//! Returns the azimuth.
inline double& QwtPointPolar::rAzimuth() noexcept
{
    return m_azimuth;
}

//! Sets the radius to radius.
inline void QwtPointPolar::setRadius( double radius ) noexcept
{
    m_radius = radius;
}

//! Sets the azimuth to azimuth.
inline void QwtPointPolar::setAzimuth( double azimuth ) noexcept
{
    m_azimuth = azimuth;
}

/*!
    \brief Compare 2 points

    Two points are equal to each other if radius and
    azimuth-coordinates are the same. Points are not equal, when
    the azimuth differs, but other.azimuth() == azimuth() % (2 * PI).

    \return True if the point is equal to other; otherwise return false.

    \sa normalized()
 */
constexpr bool QwtPointPolar::operator==(
    const QwtPointPolar& other ) const noexcept
{
    return m_radius == other.m_radius && m_azimuth == other.m_azimuth;
}

/*!
    Compare 2 points

    Two points are equal to each other if radius and
    azimuth-coordinates are the same. Points are not equal, when
    the azimuth differs, but other.azimuth() == azimuth() % (2 * PI).

    \return True if the point is not equal to other; otherwise return false.
    \sa normalized()
 */
constexpr bool QwtPointPolar::operator!=(
    const QwtPointPolar& other ) const noexcept
{
    return m_radius != other.m_radius || m_azimuth != other.m_azimuth;
}

inline QPoint qwtPolar2Pos( const QPoint& pole,
    double radius, double angle )
{
    const double x = pole.x() + radius * std::cos( angle );
    const double y = pole.y() - radius * std::sin( angle );

    return QPoint( qRound( x ), qRound( y ) );
}

inline QPoint qwtDegree2Pos( const QPoint& pole,
    double radius, double angle )
{
    return qwtPolar2Pos( pole, radius, angle / 180.0 * M_PI );
}

inline QPointF qwtPolar2Pos( const QPointF& pole,
    double radius, double angle )
{
    const double x = pole.x() + radius * std::cos( angle );
    const double y = pole.y() - radius * std::sin( angle );

    return QPointF( x, y);
}

inline QPointF qwtDegree2Pos( const QPointF& pole,
    double radius, double angle )
{
    return qwtPolar2Pos( pole, radius, angle / 180.0 * M_PI );
}

inline QPointF qwtFastPolar2Pos( const QPointF& pole,
    double radius, double angle )
{
    const double x = pole.x() + radius * qFastCos( angle );
    const double y = pole.y() - radius * qFastSin( angle );

    return QPointF( x, y);
}

inline QPointF qwtFastDegree2Pos( const QPointF& pole,
    double radius, double angle )
{
    return qwtFastPolar2Pos( pole, radius, angle / 180.0 * M_PI );
}

inline QwtPointPolar qwtFastPos2Polar( const QPointF& pos )
{
    return QwtPointPolar( qwtFastAtan2( pos.y(), pos.x() ),
        qwtHypot( pos.x(), pos.y() ) );
}

#endif
