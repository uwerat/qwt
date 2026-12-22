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
constexpr int qwtFuzzyCompare( double value1, double value2,
    double intervalSize ) noexcept
{
    return ( value2 - value1 > qAbs( 1.0e-6 * intervalSize ) ) ? -1
         : ( value1 - value2 > qAbs( 1.0e-6 * intervalSize ) ) ? 1 : 0;
}

//! Return the square of a number
constexpr double qwtSqr( double x ) noexcept
{
    return x * x;
}

//! Approximation of arc tangent ( error below 0,005 radians )
constexpr double qwtFastAtan( double x ) noexcept
{
    return ( x < -1.0 ) ? ( -M_PI_2 - x / ( x * x + 0.28 ) )
         : ( x > 1.0 ) ? ( M_PI_2 - x / ( x * x + 0.28 ) )
         : ( x / ( 1.0 + x * x * 0.28 ) );
}

//! Approximation of arc tangent ( error below 0,005 radians )
constexpr double qwtFastAtan2( double y, double x ) noexcept
{
    return ( x > 0.0 ) ? qwtFastAtan( y / x )
         : ( x < 0.0 ) ? ( ( y >= 0.0 )
            ? qwtFastAtan( y / x ) + M_PI
            : qwtFastAtan( y / x ) - M_PI )
         : ( y < 0.0 ) ? -M_PI_2
         : ( y > 0.0 ) ? M_PI_2
         : 0.0;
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
constexpr double qwtCubicPolynomial( double x,
    double a, double b, double c, double d ) noexcept
{
    return ( ( ( a * x ) + b ) * x + c ) * x + d;
}

#endif
