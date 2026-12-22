/******************************************************************************
 * Qwt Widget Library
 * Copyright (C) 1997   Josef Wilgen
 * Copyright (C) 2002   Uwe Rathmann
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the Qwt License, Version 1.0
 *****************************************************************************/

#ifndef QWT_AXIS_H
#define QWT_AXIS_H

#include "qwt_global.h"

/*!
   Enums and methods for axes
 */
namespace QwtAxis
{
    //! \brief Axis position
    enum Position
    {
        //! Y axis left of the canvas
        YLeft,

        //! Y axis right of the canvas
        YRight,

        //! X axis below the canvas
        XBottom,

        //! X axis above the canvas
        XTop
    };

    //! \brief Number of axis positions
    enum { AxisPositions = XTop + 1 };

    constexpr bool isValid( int axisPos ) noexcept;
    constexpr bool isYAxis( int axisPos ) noexcept;
    constexpr bool isXAxis( int axisPos ) noexcept;
}

//! \return true, when axisPos is in the valid range [ YLeft, XTop ]
constexpr bool QwtAxis::isValid( int axisPos ) noexcept
{
    return ( axisPos >= 0 && axisPos < AxisPositions );
}

//! \return true, when axisPos is XBottom or XTop
constexpr bool QwtAxis::isXAxis( int axisPos ) noexcept
{
    return ( axisPos == XBottom ) || ( axisPos == XTop );
}

//! \return true, when axisPos is YLeft or YRight
constexpr bool QwtAxis::isYAxis( int axisPos ) noexcept
{
    return ( axisPos == YLeft ) || ( axisPos == YRight );
}

#endif
