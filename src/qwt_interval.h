/******************************************************************************
 * Qwt Widget Library
 * Copyright (C) 1997   Josef Wilgen
 * Copyright (C) 2002   Uwe Rathmann
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the Qwt License, Version 1.0
 *****************************************************************************/

#ifndef QWT_INTERVAL_H
#define QWT_INTERVAL_H

#include "qwt_global.h"
#include <qmetatype.h>

/*!
   \brief A class representing an interval

   The interval is represented by 2 doubles, the lower and the upper limit.
 */

class QWT_EXPORT QwtInterval
{
    Q_GADGET

    Q_PROPERTY( double minValue READ minValue WRITE setMinValue )
    Q_PROPERTY( double maxValue READ maxValue WRITE setMaxValue )
    Q_PROPERTY( double width READ width )
    Q_PROPERTY( BorderFlags borderFlags READ borderFlags WRITE setBorderFlags )

  public:
    /*!
       Flag indicating if a border is included or excluded
       \sa setBorderFlags(), borderFlags()
     */
    enum BorderFlag
    {
        //! Min/Max values are inside the interval
        IncludeBorders = 0x00,

        //! Min value is not included in the interval
        ExcludeMinimum = 0x01,

        //! Max value is not included in the interval
        ExcludeMaximum = 0x02,

        //! Min/Max values are not included in the interval
        ExcludeBorders = ExcludeMinimum | ExcludeMaximum
    };
    Q_ENUM( BorderFlag )

    //! Border flags
    Q_DECLARE_FLAGS( BorderFlags, BorderFlag )
    Q_FLAG( BorderFlags )

    constexpr QwtInterval() noexcept;
    constexpr QwtInterval( double minValue, double maxValue,
        BorderFlags = IncludeBorders ) noexcept;

    inline void setInterval( double minValue, double maxValue,
        BorderFlags = IncludeBorders ) noexcept;

    QwtInterval normalized() const noexcept;
    QwtInterval inverted() const noexcept;
    QwtInterval limited( double lowerBound, double upperBound ) const noexcept;

    constexpr bool operator==( const QwtInterval& ) const noexcept;
    constexpr bool operator!=( const QwtInterval& ) const noexcept;

    inline void setBorderFlags( BorderFlags ) noexcept;
    constexpr BorderFlags borderFlags() const noexcept;

    constexpr double minValue() const noexcept;
    constexpr double maxValue() const noexcept;

    constexpr double width() const noexcept;
    constexpr long double widthL() const noexcept;

    inline void setMinValue( double ) noexcept;
    inline void setMaxValue( double ) noexcept;

    bool contains( double value ) const noexcept;
    bool contains( const QwtInterval& ) const noexcept;

    bool intersects( const QwtInterval& ) const noexcept;
    QwtInterval intersect( const QwtInterval& ) const noexcept;
    QwtInterval unite( const QwtInterval& ) const noexcept;

    inline QwtInterval operator|( const QwtInterval& ) const noexcept;
    inline QwtInterval operator&( const QwtInterval& ) const noexcept;

    QwtInterval& operator|=( const QwtInterval& ) noexcept;
    QwtInterval& operator&=( const QwtInterval& ) noexcept;

    QwtInterval extend( double value ) const noexcept;
    inline QwtInterval operator|( double ) const noexcept;
    QwtInterval& operator|=( double ) noexcept;

    constexpr bool isValid() const noexcept;
    constexpr bool isNull() const noexcept;
    inline void invalidate() noexcept;

    QwtInterval symmetrize( double value ) const noexcept;

  private:
    double m_minValue;
    double m_maxValue;
    BorderFlags m_borderFlags;
};

Q_DECLARE_OPERATORS_FOR_FLAGS( QwtInterval::BorderFlags )
Q_DECLARE_METATYPE( QwtInterval )
QT_BEGIN_NAMESPACE
Q_DECLARE_TYPEINFO( QwtInterval, Q_PRIMITIVE_TYPE );
QT_END_NAMESPACE

/*!
   \brief Default Constructor

   Creates an invalid interval [0.0, -1.0]
   \sa setInterval(), isValid()
 */
constexpr QwtInterval::QwtInterval() noexcept
    : QwtInterval( 0.0, -1.0, IncludeBorders )
{
}

/*!
   Constructor

   Build an interval with from min/max values

   \param minValue Minimum value
   \param maxValue Maximum value
   \param borderFlags Include/Exclude borders
 */
constexpr QwtInterval::QwtInterval(
        double minValue, double maxValue, BorderFlags borderFlags ) noexcept
    : m_minValue( minValue )
    , m_maxValue( maxValue )
    , m_borderFlags( borderFlags )
{
}

/*!
   Assign the limits of the interval

   \param minValue Minimum value
   \param maxValue Maximum value
   \param borderFlags Include/Exclude borders
 */
inline void QwtInterval::setInterval(
    double minValue, double maxValue, BorderFlags borderFlags ) noexcept
{
    m_minValue = minValue;
    m_maxValue = maxValue;
    m_borderFlags = borderFlags;
}

/*!
   Change the border flags

   \param borderFlags Or'd BorderMode flags
   \sa borderFlags()
 */
inline void QwtInterval::setBorderFlags( BorderFlags borderFlags ) noexcept
{
    m_borderFlags = borderFlags;
}

/*!
   \return Border flags
   \sa setBorderFlags()
 */
constexpr QwtInterval::BorderFlags QwtInterval::borderFlags() const noexcept
{
    return m_borderFlags;
}

/*!
   Assign the lower limit of the interval

   \param minValue Minimum value
 */
inline void QwtInterval::setMinValue( double minValue ) noexcept
{
    m_minValue = minValue;
}

/*!
   Assign the upper limit of the interval

   \param maxValue Maximum value
 */
inline void QwtInterval::setMaxValue( double maxValue ) noexcept
{
    m_maxValue = maxValue;
}

//! \return Lower limit of the interval
constexpr double QwtInterval::minValue() const noexcept
{
    return m_minValue;
}

//! \return Upper limit of the interval
constexpr double QwtInterval::maxValue() const noexcept
{
    return m_maxValue;
}

/*!
   A interval is valid when minValue() <= maxValue().
   In case of QwtInterval::ExcludeBorders it is true
   when minValue() < maxValue()

   \return True, when the interval is valid
 */
constexpr bool QwtInterval::isValid() const noexcept
{
    return ( m_borderFlags & ExcludeBorders )
        ? ( m_minValue < m_maxValue )
        : ( m_minValue <= m_maxValue );
}

/*!
   \brief Return the width of an interval

   The width of invalid intervals is 0.0, otherwise the result is
   maxValue() - minValue().

   \return Interval width
   \sa isValid()
 */
constexpr double QwtInterval::width() const noexcept
{
    return isValid() ? ( m_maxValue - m_minValue ) : 0.0;
}

/*!
   \brief Return the width of an interval as long double

   The width of invalid intervals is 0.0, otherwise the result is
   maxValue() - minValue().

   \return Interval width
   \sa isValid()
 */
constexpr long double QwtInterval::widthL() const noexcept
{
    return isValid()
        ? static_cast< long double >( m_maxValue )
          - static_cast< long double >( m_minValue )
        : 0.0L;
}

/*!
   \brief Intersection of two intervals

   \param other Interval to intersect with
   \return Intersection of this and other

   \sa intersect()
 */
inline QwtInterval QwtInterval::operator&(
    const QwtInterval& other ) const noexcept
{
    return intersect( other );
}

/*!
   Union of two intervals

   \param other Interval to unite with
   \return Union of this and other

   \sa unite()
 */
inline QwtInterval QwtInterval::operator|(
    const QwtInterval& other ) const noexcept
{
    return unite( other );
}

/*!
   \brief Compare two intervals

   \param other Interval to compare with
   \return True, when this and other are equal
 */
constexpr bool QwtInterval::operator==(
    const QwtInterval& other ) const noexcept
{
    return ( m_minValue == other.m_minValue ) &&
           ( m_maxValue == other.m_maxValue ) &&
           ( m_borderFlags == other.m_borderFlags );
}
/*!
   \brief Compare two intervals

   \param other Interval to compare with
   \return True, when this and other are not equal
 */
constexpr bool QwtInterval::operator!=(
    const QwtInterval& other ) const noexcept
{
    return ( !( *this == other ) );
}

/*!
   Extend an interval

   \param value Value
   \return Extended interval
   \sa extend()
 */
inline QwtInterval QwtInterval::operator|( double value ) const noexcept
{
    return extend( value );
}

//! \return true, if isValid() && (minValue() >= maxValue())
constexpr bool QwtInterval::isNull() const noexcept
{
    return isValid() && m_minValue >= m_maxValue;
}

/*!
   Invalidate the interval

   The limits are set to interval [0.0, -1.0]
   \sa isValid()
 */
inline void QwtInterval::invalidate() noexcept
{
    m_minValue = 0.0;
    m_maxValue = -1.0;
}

#ifndef QT_NO_DEBUG_STREAM
QWT_EXPORT QDebug operator<<( QDebug, const QwtInterval& );
#endif

#endif
