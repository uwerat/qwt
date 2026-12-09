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

/*
    On systems, where qreal is a float you often run into
    compiler issues with qMin/qMax because of accidentally
    comparing doubles with floats.

    Nowadays it is very unlikely to have a platform where
    Qt has been configured with "-qreal float". Nontheless
    we still use the macros below for the implementation of Qwt.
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

#endif
