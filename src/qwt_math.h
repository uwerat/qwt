/******************************************************************************
 * Qwt Widget Library
 * Copyright (C) 1997   Josef Wilgen
 * Copyright (C) 2002   Uwe Rathmann
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the Qwt License, Version 1.0
 *****************************************************************************/

#ifndef QWT_MATH_H
#define QWT_MATH_H

#include "qwt_global.h"
#include <qmath.h>

/*
    On systems, where qreal is a float you often run into
    compiler issues with qMin/qMax.
 */

//! \return Minimum of a and b.
constexpr inline float qwtMinF( float a, float b )
{
    return ( a < b ) ? a : b;
}

//! \return Minimum of a and b.
constexpr inline double qwtMinF( double a, double b )
{
    return ( a < b ) ? a : b;
}

//! \return Minimum of a and b.
constexpr inline qreal qwtMinF( float a, double b )
{
    return ( a < b ) ? a : b;
}

//! \return Minimum of a and b.
constexpr inline qreal qwtMinF( double a, float b )
{
    return ( a < b ) ? a : b;
}

//! \return Maximum of a and b.
constexpr inline float qwtMaxF( float a, float b )
{
    return ( a < b ) ? b : a;
}

//! \return Maximum of a and b.
constexpr inline double qwtMaxF( double a, double b )
{
    return ( a < b ) ? b : a;
}

//! \return Maximum of a and b.
constexpr inline qreal qwtMaxF( float a, double b )
{
    return ( a < b ) ? b : a;
}

//! \return Maximum of a and b.
constexpr inline qreal qwtMaxF( double a, float b )
{
    return ( a < b ) ? b : a;
}

QWT_EXPORT double qwtNormalizeRadians( double radians );
QWT_EXPORT double qwtNormalizeDegrees( double degrees );
QWT_EXPORT quint32 qwtRand();

/*!
   \brief Compare 2 values, relative to an interval

   Values are "equal", when :
   \f$\cdot value2 - value1 <= abs(intervalSize * 10e^{-6})\f$

   \param value1 First value to compare
   \param value2 Second value to compare
   \param intervalSize interval size

   \return 0: if equal, -1: if value2 > value1, 1: if value1 > value2
 */
inline int qwtFuzzyCompare( double value1, double value2, double intervalSize )
{
    const double eps = qAbs( 1.0e-6 * intervalSize );

    if ( value2 - value1 > eps )
        return -1;

    if ( value1 - value2 > eps )
        return 1;

    return 0;
}

//! Return the square of a number
inline double qwtSqr( double x )
{
    return x * x;
}

//! Approximation of arc tangent ( error below 0,005 radians )
inline double qwtFastAtan( double x )
{
    if ( x < -1.0 )
        return -M_PI_2 - x / ( x * x + 0.28 );

    if ( x > 1.0 )
        return M_PI_2 - x / ( x * x + 0.28 );

    return x / ( 1.0 + x * x * 0.28 );
}

//! Approximation of arc tangent ( error below 0,005 radians )
inline double qwtFastAtan2( double y, double x )
{
    if ( x > 0 )
        return qwtFastAtan( y / x );

    if ( x < 0 )
    {
        const double d = qwtFastAtan( y / x );
        return ( y >= 0 ) ? d + M_PI : d - M_PI;
    }

    if ( y < 0.0 )
        return -M_PI_2;

    if ( y > 0.0 )
        return M_PI_2;

    return 0.0;
}

/* !
   \brief Calculate a value of a cubic polynomial

   \param x Value
   \param a Cubic coefficient
   \param b Quadratic coefficient
   \param c Linear coefficient
   \param d Constant offset

   \return Value of the polyonom for x
 */
constexpr inline double qwtCubicPolynomial( double x,
    double a, double b, double c, double d )
{
    return ( ( ( a * x ) + b ) * x + c ) * x + d;
}

/*!
    The same as qCeil
    \return Ceiling of value.
 */
inline int qwtCeil( qreal value )
{
    using std::ceil;
    return int( ceil( value ) );
}
/*!
    The same as qFloor
    \return Floor of value.
 */
inline int qwtFloor( qreal value )
{
    using std::floor;
    return int( floor( value ) );
}

#endif
