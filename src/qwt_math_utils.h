/******************************************************************************
 * Qwt Widget Library
 * Copyright (C) 1997   Josef Wilgen
 * Copyright (C) 2002   Uwe Rathmann
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the Qwt License, Version 1.0
 *****************************************************************************/

#ifndef QWT_MATH_UTILS_H
#define QWT_MATH_UTILS_H

#include "qwt_qt_compat.h"
#include <qpoint.h>
#include <cmath>

/*
    On systems, where qreal is a float you often run into
    compiler issues with qMin/qMax because of accidentally
    comparing doubles with floats.

    Nowadays it is very unlikely to have a platform where
    Qt has been configured with "-qreal float". Nontheless
    we still use the macros below for the implementation of Qwt.
 */

//! \return Minimum of a and b.
constexpr float qwtMinF( float a, float b ) noexcept
{
    return ( a < b ) ? a : b;
}

//! \return Minimum of a and b.
constexpr double qwtMinF( double a, double b ) noexcept
{
    return ( a < b ) ? a : b;
}

//! \return Minimum of a and b.
constexpr qreal qwtMinF( float a, double b ) noexcept
{
    return ( a < b ) ? a : b;
}

//! \return Minimum of a and b.
constexpr qreal qwtMinF( double a, float b ) noexcept
{
    return ( a < b ) ? a : b;
}

//! \return Maximum of a and b.
constexpr float qwtMaxF( float a, float b ) noexcept
{
    return ( a < b ) ? b : a;
}

//! \return Maximum of a and b.
constexpr double qwtMaxF( double a, double b ) noexcept
{
    return ( a < b ) ? b : a;
}

//! \return Maximum of a and b.
constexpr qreal qwtMaxF( float a, double b ) noexcept
{
    return ( a < b ) ? b : a;
}

//! \return Maximum of a and b.
constexpr qreal qwtMaxF( double a, float b ) noexcept
{
    return ( a < b ) ? b : a;
}

/*!
    \brief Returns a non-negative index.

    If \a index is negative, 0 is returned.
    Otherwise, \a index is returned unchanged.
*/
constexpr qwtsizetype qwtNormalizedIndex( qwtsizetype index ) noexcept
{
    return ( index >= 0 ) ? index : 0;
}

/*
    Since Qt 6.10 some additional checks/assertions have been
    added to qFloor/qCeil when being built in debug mode.
    As values might be from application code we don't want
    these assertions.
 */

// #define QWT_MATH_VALUE_CHECKS

#ifdef QWT_MATH_VALUE_CHECKS
#include <qmath.h>
#endif

/*!
    The same as qCeil without additional checks that happen
    when Qt has been built in debug mode. 

    \return Ceiling of value.
 */
inline int qwtCeil( qreal value ) noexcept
{
#ifdef QWT_MATH_VALUE_CHECKS
    return qCeil( value );
#else
    using std::ceil;
    return int( ceil( value ) );
#endif
}
/*!
    The same as qFloor without additional checks that happen
    when Qt has been built in debug mode

    \return Floor of value.
 */
inline int qwtFloor( qreal value ) noexcept
{
#ifdef QWT_MATH_VALUE_CHECKS
    return qFloor( value );
#else
    using std::floor;
    return int( floor( value ) );
#endif
}

#undef QWT_MATH_VALUE_CHECKS

/*!
   \brief Calculate the Euclidean norm of (x, y)

   Returns \c sqrt( x * x + y * y ).

   Unlike std::hypot() this implementation is inlined and usually compiles
   to a single square root instruction without scaling, branches or special
   case handling. This makes it significantly faster for performance
   critical code.

   The trade-off is that x * x + y * y may overflow or underflow for very
   large or very small values, resulting in inf or 0.

   \param x First component
   \param y Second component
   \return Euclidean norm of (x, y)
 */
inline double qwtHypot( double x, double y ) noexcept
{
    return std::sqrt( x * x + y * y );
}

/*!
   \brief Calculate the Euclidean distance between two points

   \param x1 X coordinate of the first point
   \param y1 Y coordinate of the first point
   \param x2 X coordinate of the second point
   \param y2 Y coordinate of the second point
   \return Euclidean distance between both points

   \sa qwtHypot()
 */
inline double qwtEuclideanDistance( double x1, double y1, double x2, double y2 ) noexcept
{
    return qwtHypot( x2 - x1, y2 - y1 );
}

/*!
   \brief Calculate the Euclidean distance between two points

   \param p1 First point
   \param p2 Second point
   \return Euclidean distance between both points

   \sa qwtHypot()
 */
inline double qwtEuclideanDistance( const QPointF& p1, const QPointF& p2 ) noexcept
{
    return qwtEuclideanDistance( p1.x(), p1.y(), p2.x(), p2.y() );
}

#endif
