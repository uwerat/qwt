/******************************************************************************
 * Qwt Widget Library
 * Copyright (C) 1997   Josef Wilgen
 * Copyright (C) 2002   Uwe Rathmann
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the Qwt License, Version 1.0
 *****************************************************************************/

#include "qwt_arrow_button.h"
#include "qwt_widget_utils.h"

#include <qpainter.h>
#include <qstyle.h>
#include <qstyleoption.h>
#include <qevent.h>

class QwtArrowButton::PrivateData
{
  public:
    enum
    {
        MaxNum = 3,
        Margin = 2,
        Spacing = 1
    };

    int num;
    Qt::ArrowType arrowType;
};

/*!
   \param num Number of arrows
   \param arrowType see Qt::ArrowType in the Qt docs.
   \param parent Parent widget
 */
QwtArrowButton::QwtArrowButton( int num, Qt::ArrowType arrowType, QWidget* parent )
    : QPushButton( parent )
    , m_data( new PrivateData )
{
    using P = PrivateData;

    m_data->num = qBound<int>( 1, num, P::MaxNum );
    m_data->arrowType = arrowType;

    setAutoRepeat( true );
    setAutoDefault( false );

    switch ( m_data->arrowType )
    {
        case Qt::LeftArrow:
        case Qt::RightArrow:
            setSizePolicy( QSizePolicy::Expanding,
                QSizePolicy::Fixed );
            break;
        default:
            setSizePolicy( QSizePolicy::Fixed,
                QSizePolicy::Expanding );
    }
}

//! Destructor
QwtArrowButton::~QwtArrowButton()
{
}

/*!
   \brief The direction of the arrows
 */
Qt::ArrowType QwtArrowButton::arrowType() const
{
    return m_data->arrowType;
}

/*!
   \brief The number of arrows
 */
int QwtArrowButton::num() const
{
    return m_data->num;
}

/*!
   \return the bounding rectangle for the label
 */
QRect QwtArrowButton::labelRect() const
{
    using P = PrivateData;

    const int m = P::Margin;

    QRect r = rect();
    r.setRect( r.x() + m, r.y() + m,
        r.width() - 2 * m, r.height() - 2 * m );

    if ( isDown() )
    {
        QStyleOptionButton option;
        option.initFrom( this );
        option.features = QStyleOptionButton::None;

        if ( isFlat() )
            option.features |= QStyleOptionButton::Flat;
        if ( menu() )
            option.features |= QStyleOptionButton::HasMenu;
        if ( autoDefault() || isDefault() )
            option.features |= QStyleOptionButton::AutoDefaultButton;
        if ( isDefault() )
            option.features |= QStyleOptionButton::DefaultButton;

        option.state |= QStyle::State_Sunken;

        const int ph = style()->pixelMetric(
            QStyle::PM_ButtonShiftHorizontal, &option, this );

        const int pv = style()->pixelMetric(
            QStyle::PM_ButtonShiftVertical, &option, this );

        r.translate( ph, pv );
    }

    return r;
}

/*!
   Paint event handler
   \param event Paint event
 */
void QwtArrowButton::paintEvent( QPaintEvent* event )
{
    Inherited::paintEvent( event );
    QPainter painter( this );
    drawButtonLabel( &painter );
}

/*!
   \brief Draw the button label

   \param painter Painter
   \sa The Qt Manual for QPushButton
 */
void QwtArrowButton::drawButtonLabel( QPainter* painter )
{
    using P = PrivateData;

    const bool isVertical = m_data->arrowType == Qt::UpArrow ||
        m_data->arrowType == Qt::DownArrow;

    const QRect r = labelRect();
    QSize boundingSize = labelRect().size();
    if ( isVertical )
        boundingSize.transpose();

    const int w =
        ( boundingSize.width() - ( P::MaxNum - 1 ) * P::Spacing ) / P::MaxNum;

    QSize arrow = arrowSize( Qt::RightArrow,
        QSize( w, boundingSize.height() ) );

    if ( isVertical )
        arrow.transpose();

    QRect contentsSize; // aligned rect where to paint all arrows
    if ( m_data->arrowType == Qt::LeftArrow || m_data->arrowType == Qt::RightArrow )
    {
        contentsSize.setWidth( m_data->num * arrow.width()
            + ( m_data->num - 1 ) * P::Spacing );
        contentsSize.setHeight( arrow.height() );
    }
    else
    {
        contentsSize.setWidth( arrow.width() );
        contentsSize.setHeight( m_data->num * arrow.height()
            + ( m_data->num - 1 ) * P::Spacing );
    }

    QRect arrowRect( contentsSize );
    arrowRect.moveCenter( r.center() );
    arrowRect.setSize( arrow );

    painter->save();
    for ( int i = 0; i < m_data->num; i++ )
    {
        drawArrow( painter, arrowRect, m_data->arrowType );

        int dx = 0;
        int dy = 0;

        if ( isVertical )
            dy = arrow.height() + P::Spacing;
        else
            dx = arrow.width() + P::Spacing;

        arrowRect.translate( dx, dy );
    }
    painter->restore();

    if ( hasFocus() )
    {
        QStyleOptionFocusRect option;
        option.initFrom( this );
        option.backgroundColor = palette().color( QPalette::Window );

        style()->drawPrimitive( QStyle::PE_FrameFocusRect,
            &option, painter, this );
    }
}

/*!
    Draw an arrow int a bounding rectangle

    \param painter Painter
    \param r Rectangle where to paint the arrow
    \param arrowType Arrow type
 */
void QwtArrowButton::drawArrow( QPainter* painter,
    const QRect& r, Qt::ArrowType arrowType ) const
{
    QPolygon pa( 3 );

    switch ( arrowType )
    {
        case Qt::UpArrow:
            pa.setPoint( 0, r.bottomLeft() );
            pa.setPoint( 1, r.bottomRight() );
            pa.setPoint( 2, r.center().x(), r.top() );
            break;
        case Qt::DownArrow:
            pa.setPoint( 0, r.topLeft() );
            pa.setPoint( 1, r.topRight() );
            pa.setPoint( 2, r.center().x(), r.bottom() );
            break;
        case Qt::RightArrow:
            pa.setPoint( 0, r.topLeft() );
            pa.setPoint( 1, r.bottomLeft() );
            pa.setPoint( 2, r.right(), r.center().y() );
            break;
        case Qt::LeftArrow:
            pa.setPoint( 0, r.topRight() );
            pa.setPoint( 1, r.bottomRight() );
            pa.setPoint( 2, r.left(), r.center().y() );
            break;
        default:
            break;
    }

    painter->save();

    painter->setRenderHint( QPainter::Antialiasing, true );
    painter->setPen( Qt::NoPen );
    painter->setBrush( palette().brush( QPalette::ButtonText ) );
    painter->drawPolygon( pa );

    painter->restore();
}

/*!
   \return a size hint
 */
QSize QwtArrowButton::sizeHint() const
{
    const QSize hint = minimumSizeHint();
    return QwtWidgetUtils::expandedToGlobalStrut( hint );
}

/*!
   \brief Return a minimum size hint
 */
QSize QwtArrowButton::minimumSizeHint() const
{
    using P = PrivateData;

    const QSize asz = arrowSize( Qt::RightArrow, QSize() );

    QSize sz(
        2 * P::Margin + ( P::MaxNum - 1 ) * P::Spacing + P::MaxNum * asz.width(),
        2 * P::Margin + asz.height()
        );

    if ( m_data->arrowType == Qt::UpArrow || m_data->arrowType == Qt::DownArrow )
        sz.transpose();

    QStyleOption styleOption;
    styleOption.initFrom( this );

    sz = style()->sizeFromContents( QStyle::CT_PushButton,
        &styleOption, sz, this );

    return sz;
}

/*!
   Calculate the size for a arrow that fits into a rectangle of a given size

   \param arrowType Arrow type
   \param boundingSize Bounding size
   \return Size of the arrow
 */
QSize QwtArrowButton::arrowSize( Qt::ArrowType arrowType,
    const QSize& boundingSize ) const
{
    QSize bs = boundingSize;
    if ( arrowType == Qt::UpArrow || arrowType == Qt::DownArrow )
        bs.transpose();

    const int MinLen = 2;
    const QSize sz = bs.expandedTo(
        QSize( MinLen, 2 * MinLen - 1 ) ); // minimum

    int w = sz.width();
    int h = 2 * w - 1;

    if ( h > sz.height() )
    {
        h = sz.height();
        w = ( h + 1 ) / 2;
    }

    QSize arrSize( w, h );
    if ( arrowType == Qt::UpArrow || arrowType == Qt::DownArrow )
        arrSize.transpose();

    return arrSize;
}

/*!
   \brief autoRepeat for the space keys
 */
void QwtArrowButton::keyPressEvent( QKeyEvent* event )
{
    if ( event->isAutoRepeat() && event->key() == Qt::Key_Space )
        Q_EMIT clicked();

    Inherited::keyPressEvent( event );
}
