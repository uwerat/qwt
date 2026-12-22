/******************************************************************************
 * QwtPolar Widget Library
 * Copyright (C) 2008   Uwe Rathmann
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the Qwt License, Version 1.0
 *****************************************************************************/

#include "qwt_point_polar.h"
#include "qwt_math_utils.h"

static QwtPointPolar qwtPointToPolar( const QPointF& point )
{
    return QwtPointPolar( point );
}

static QPointF qwtPolarToPoint( const QwtPointPolar& point )
{
    return point.toPoint();
}

namespace
{
    static const struct RegisterQwtPointPolar
    {
        inline RegisterQwtPointPolar()
        {
            qRegisterMetaType< QwtPointPolar >();

            QMetaType::registerConverter< QPointF, QwtPointPolar >( qwtPointToPolar );
            QMetaType::registerConverter< QwtPointPolar, QPointF >( qwtPolarToPoint );
        }

    } qwtRegisterQwtPointPolar;
}

/*!
   Convert and assign values from a point in Cartesian coordinates

   \param p Point in Cartesian coordinates
   \sa setPoint(), toPoint()
 */
QwtPointPolar::QwtPointPolar( const QPointF& p ) noexcept
{
    m_radius = std::sqrt( qwtSqr( p.x() ) + qwtSqr( p.y() ) );
    m_azimuth = std::atan2( p.y(), p.x() );
}

/*!
   Convert and assign values from a point in Cartesian coordinates
   \param p Point in Cartesian coordinates
 */
void QwtPointPolar::setPoint( const QPointF& p ) noexcept
{
    m_radius = std::sqrt( qwtSqr( p.x() ) + qwtSqr( p.y() ) );
    m_azimuth = std::atan2( p.y(), p.x() );
}

/*!
   Convert and return values in Cartesian coordinates

   \return Converted point in Cartesian coordinates

   \note Invalid or null points will be returned as QPointF(0.0, 0.0)
   \sa isValid(), isNull()
 */
QPointF QwtPointPolar::toPoint() const noexcept
{
    if ( m_radius <= 0.0 )
        return QPointF( 0.0, 0.0 );

    const double x = m_radius * std::cos( m_azimuth );
    const double y = m_radius * std::sin( m_azimuth );

    return QPointF( x, y );
}

/*!
   Normalize radius and azimuth

   When the radius is < 0.0 it is set to 0.0. The azimuth is
   a value >= 0.0 and < 2 * M_PI.

   \return Normalized point
 */
QwtPointPolar QwtPointPolar::normalized() const noexcept
{
    const double radius = qwtMaxF( m_radius, 0.0 );

    double azimuth = m_azimuth;
    if ( azimuth < -2.0 * M_PI || azimuth >= 2 * M_PI )
        azimuth = std::fmod( m_azimuth, 2 * M_PI );

    if ( azimuth < 0.0 )
        azimuth += 2 * M_PI;

    return QwtPointPolar( azimuth, radius );
}

#ifndef QT_NO_DEBUG_STREAM

#include <qdebug.h>

QDebug operator<<( QDebug debug, const QwtPointPolar& point )
{
    debug.nospace() << "QwtPointPolar("
                    << point.azimuth() << "," << point.radius() << ")";

    return debug.space();
}

#endif

#include "moc_qwt_point_polar.cpp"
