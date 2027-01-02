/******************************************************************************
 * Qwt Widget Library
 * Copyright (C) 1997   Josef Wilgen
 * Copyright (C) 2002   Uwe Rathmann
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the Qwt License, Version 1.0
 *****************************************************************************/

#ifndef QWT_COLUMN_SYMBOL_H
#define QWT_COLUMN_SYMBOL_H

#include "qwt_global.h"
#include "qwt_interval.h"

#include <qnamespace.h>
#include <qmetatype.h>
#include <qobjectdefs.h>
#include <memory>

QT_FORWARD_DECLARE_CLASS( QPainter );
QT_FORWARD_DECLARE_CLASS( QPalette );
QT_FORWARD_DECLARE_CLASS( QRectF );

/*!
    \brief Directed rectangle representing bounding rectangle and orientation
    of a column.
 */
class QWT_EXPORT QwtColumnRect
{
    Q_GADGET

    Q_PROPERTY( QwtInterval hInterval MEMBER hInterval )
    Q_PROPERTY( QwtInterval vInterval MEMBER vInterval )
    Q_PROPERTY( Direction direction MEMBER direction )
    Q_PROPERTY( Qt::Orientation orientation READ orientation )

  public:
    //! Direction of the column
    enum Direction
    {
        //! From left to right
        LeftToRight,

        //! From right to left
        RightToLeft,

        //! From bottom to top
        BottomToTop,

        //! From top to bottom
        TopToBottom
    };
    Q_ENUM( Direction )

    //! Build an rectangle with invalid intervals directed BottomToTop.
    constexpr QwtColumnRect() noexcept
        : direction( BottomToTop )
    {
    }

    //! \return A normalized QRect built from the intervals
    QRectF toRect() const noexcept;

    //! \return Orientation
    constexpr Qt::Orientation orientation() const noexcept
    {
        return ( direction == LeftToRight || direction == RightToLeft )
            ? Qt::Horizontal : Qt::Vertical;
    }

    //! Interval for the horizontal coordinates
    QwtInterval hInterval;

    //! Interval for the vertical coordinates
    QwtInterval vInterval;

    //! Direction
    Direction direction;
};

//! A drawing primitive for columns
class QWT_EXPORT QwtColumnSymbol
{
  public:
    /*!
       Style
       \sa setStyle(), style()
     */
    enum Style
    {
        //! No Style, the symbol draws nothing
        NoStyle = -1,

        /*!
           The column is painted with a frame depending on the frameStyle()
           and lineWidth() using the palette().
         */
        Box,

        /*!
           Styles >= QwtColumnSymbol::UserStyle are reserved for derived
           classes of QwtColumnSymbol that overload draw() with
           additional application specific symbol types.
         */
        UserStyle = 1000
    };

    /*!
       Frame Style used in Box style().
       \sa Style, setFrameStyle(), frameStyle(), setStyle(), setPalette()
     */
    enum FrameStyle
    {
        //! No frame
        NoFrame,

        //! A plain frame style
        Plain,

        //! A raised frame style
        Raised
    };

  public:
    explicit QwtColumnSymbol( Style = NoStyle );
    virtual ~QwtColumnSymbol();

    void setFrameStyle( FrameStyle );
    FrameStyle frameStyle() const;

    void setLineWidth( int width );
    int lineWidth() const;

    void setPalette( const QPalette& );
    const QPalette& palette() const;

    void setStyle( Style );
    Style style() const;

    virtual void draw( QPainter*, const QwtColumnRect& ) const;

  protected:
    void drawBox( QPainter*, const QwtColumnRect& ) const;

  private:
    Q_DISABLE_COPY(QwtColumnSymbol)

    class PrivateData;
    std::unique_ptr< PrivateData > m_data;
};

Q_DECLARE_METATYPE( QwtColumnRect )
QT_BEGIN_NAMESPACE
Q_DECLARE_TYPEINFO( QwtColumnRect, Q_PRIMITIVE_TYPE );
QT_END_NAMESPACE

#endif
