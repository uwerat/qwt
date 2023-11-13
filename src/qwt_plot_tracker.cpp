/******************************************************************************
 * Qwt Widget Library
 * Copyright (C) 1997   Josef Wilgen
 * Copyright (C) 2002   Uwe Rathmann
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the Qwt License, Version 1.0
 *****************************************************************************/

#include "qwt_plot_tracker.h"
#include "qwt_plot.h"
#include "qwt_scale_map.h"
#include "qwt_text.h"
#include "qwt_graphic.h"
#include "qwt_dyngrid_layout.h"
#include "qwt_picker_machine.h"
#include "qwt_painter.h"
#include "qwt_math.h"

#include <qlayoutitem.h>
#include <qpainter.h>

namespace
{
    class LayoutItem QWT_FINAL : public QLayoutItem
    {
      public:
        LayoutItem( const QwtPlotTracker* );

        virtual Qt::Orientations expandingDirections() const QWT_OVERRIDE;
        virtual QRect geometry() const QWT_OVERRIDE;
        virtual bool hasHeightForWidth() const QWT_OVERRIDE;
        virtual int heightForWidth( int ) const QWT_OVERRIDE;
        virtual bool isEmpty() const QWT_OVERRIDE;
        virtual QSize maximumSize() const QWT_OVERRIDE;
        virtual int minimumHeightForWidth( int ) const QWT_OVERRIDE;
        virtual QSize minimumSize() const QWT_OVERRIDE;
        virtual void setGeometry( const QRect& ) QWT_OVERRIDE;
        virtual QSize sizeHint() const QWT_OVERRIDE;

        inline void setIcon( const QwtGraphic& icon ) { m_icon = icon; };
        inline const QwtGraphic& icon() const { return m_icon; }

        inline void setText( const QwtText& text ) { m_text = text; };
        inline const QwtText& text() const { return m_text; }

      private:
        const QwtPlotTracker* m_tracker;

        QwtGraphic m_icon;
        QwtText m_text;

        QRect m_rect;
    };

    LayoutItem::LayoutItem( const QwtPlotTracker* tracker )
        : m_tracker( tracker )
    {
    }

    Qt::Orientations LayoutItem::expandingDirections() const
    {
        return Qt::Horizontal;
    }

    bool LayoutItem::isEmpty() const
    {
        return false;
    }

    bool LayoutItem::hasHeightForWidth() const
    {
        return true;
    }

    int LayoutItem::minimumHeightForWidth( int width ) const
    {
        return m_tracker->heightForWidth( icon(), text(), width );
    }

    int LayoutItem::heightForWidth( int width ) const
    {
        return m_tracker->heightForWidth( icon(), text(), width );
    }

    QSize LayoutItem::maximumSize() const
    {
        return QSize( QLAYOUTSIZE_MAX, QLAYOUTSIZE_MAX );
    }

    QSize LayoutItem::minimumSize() const
    {
        return m_tracker->minimumSize( icon(), text() );
    }

    QSize LayoutItem::sizeHint() const
    {
        return minimumSize();
    }

    void LayoutItem::setGeometry( const QRect& rect )
    {
        m_rect = rect;
    }

    QRect LayoutItem::geometry() const
    {
        return m_rect;
    }

    class Layout : public QwtDynGridLayout
    {
      public:
        Layout()
        {
            setMaxColumns( 2 );
            setSpacing( 0 );
            setContentsMargins( 0, 0, 0, 0 );
        }

        ~Layout()
        {
            clear();
        }

        void clear()
        {
            for ( int i = count() - 1; i >= 0; i-- )
                delete takeAt( i );
        }

        void updateItems( const QwtPlotTracker* tracker, const QPointF& trackerPosition )
        {
            const QwtPlot* plot = tracker->plot();
            if ( plot == NULL )
            {
                clear();
                return;
            }

            int index = 0;

            double pos[ QwtAxis::AxisPositions ];

            {
                using namespace QwtAxis;

                const double x = trackerPosition.x();
                const double y = trackerPosition.y();

                pos[ YLeft ] = plot->canvasMap( YLeft ).invTransform( y );
                pos[ YRight ] = plot->canvasMap( YRight ).invTransform( y );
                pos[ XBottom ] = plot->canvasMap( XBottom ).invTransform( x );
                pos[ XTop ] = plot->canvasMap( XTop ).invTransform( x );
            }

            const QwtPlotItemList& items = plot->itemList();
            for ( QwtPlotItemIterator it = items.begin(); it != items.end(); ++it )
            {
                const QwtPlotItem* plotItem = *it;

                const QPointF trackerPos(
                    pos[ plotItem->xAxis() ], pos[ plotItem->yAxis() ] );

                const QwtText label = tracker->infoAt( plotItem, trackerPos );

                if ( !label.isEmpty() )
                {
                    LayoutItem* layoutItem = nullptr;
                    if ( index < count() )
                    {
                        layoutItem = static_cast< LayoutItem* >( itemAt( index ) );
                    }
                    else
                    {
                        layoutItem = new LayoutItem( tracker );
                        addItem( layoutItem );
                    }

                    layoutItem->setText( label );

                    const QwtGraphic icon = plotItem->legendIcon(
                        0, plotItem->legendIconSize() );

                    layoutItem->setIcon( icon );

                    index++;
                }
            }

            for ( int i = count() - 1; i >= index; i-- )
                delete takeAt( i );

            invalidate();
            activate();
        }
    };
}

class QwtPlotTracker::PrivateData
{
  public:
    PrivateData()
        : borderRadius( 0 )
        , borderPen( Qt::NoPen )
        , itemMargin( 4 )
        , itemSpacing( 4 )
    {
    }

    double borderRadius;
    QPen borderPen;

    QBrush backgroundBrush;

    QPen titlePen;
    QFont titleFont;

    int itemMargin;
    int itemSpacing;

    Layout layout;
};

QwtPlotTracker::QwtPlotTracker( QWidget* canvas )
    : QwtPicker( canvas )
{
    m_data = new PrivateData;

    setStateMachine( new QwtPickerTrackerMachine() );
    setTrackerMode( AlwaysOn );
}

QwtPlotTracker::~QwtPlotTracker()
{
    delete m_data;
}

//! \return Observed plot canvas
QWidget* QwtPlotTracker::canvas()
{
    return parentWidget();
}

//! \return Observed plot canvas
const QWidget* QwtPlotTracker::canvas() const
{
    return parentWidget();
}

//! \return Plot widget, containing the observed plot canvas
QwtPlot* QwtPlotTracker::plot()
{
    QWidget* w = canvas();
    if ( w )
        w = w->parentWidget();

    return qobject_cast< QwtPlot* >( w );
}

//! \return Plot widget, containing the observed plot canvas
const QwtPlot* QwtPlotTracker::plot() const
{
    const QWidget* w = canvas();
    if ( w )
        w = w->parentWidget();

    return qobject_cast< const QwtPlot* >( w );
}

void QwtPlotTracker::setMaxColumns( uint numColums )
{
    m_data->layout.setMaxColumns( numColums );
}

uint QwtPlotTracker::maxColumns() const
{
    return m_data->layout.maxColumns();
}

void QwtPlotTracker::setBorderRadius( double radius )
{
    m_data->borderRadius = qwtMaxF( 0.0, radius );
}

double QwtPlotTracker::borderRadius() const
{
    return m_data->borderRadius;
}

void QwtPlotTracker::setBorderPen( const QPen& pen )
{
    m_data->borderPen = pen;
}

QPen QwtPlotTracker::borderPen() const
{
    return m_data->borderPen;
}

void QwtPlotTracker::setBackgroundBrush( const QBrush& brush )
{
    m_data->backgroundBrush = brush;
}

QBrush QwtPlotTracker::backgroundBrush() const
{
    return m_data->backgroundBrush;
}

void QwtPlotTracker::drawTracker( QPainter* painter ) const
{
    const Layout& layout = m_data->layout;

    const QwtText title = this->titleAt( trackerPosition() );

    int titleHeight = 0.0;
    if ( !title.isEmpty() )
    {
        titleHeight = QFontMetricsF( titleFont() ).height();
        titleHeight += 2 * m_data->itemMargin;
    }

    const QRect rect = layout.geometry();

    QRect backgroundRect = rect;
    backgroundRect.setY( rect.y() - titleHeight );

    if ( backgroundRect.isEmpty() )
        return;

    if ( m_data->borderPen != Qt::NoPen
        || m_data->backgroundBrush.style() != Qt::NoBrush )
    {
        // expanding rect by borderPen/borderRadius. TODO ...

        painter->save();

        painter->setPen( m_data->borderPen );
        painter->setBrush( m_data->backgroundBrush );

        if ( m_data->borderRadius == 0 )
        {
            QwtPainter::drawRect( painter, backgroundRect );
        }
        else
        {
            painter->setRenderHint( QPainter::Antialiasing, true );
            painter->drawRoundedRect( backgroundRect,
                m_data->borderRadius, m_data->borderRadius );
        }

        painter->restore();
    }

    if ( titleHeight > 0 )
    {
        painter->save();

        painter->setPen( titlePen() );
        painter->setFont( titleFont() );

        QRect titleRect = backgroundRect;
        titleRect.setHeight( titleHeight );

        const int m = m_data->itemMargin;
        titleRect.adjust( m, m, -m, -m );

        title.draw( painter, titleRect );

        painter->restore();
    }

    if ( !rect.isEmpty() )
    {
        for ( int i = 0; i < layout.count(); i++ )
        {
            const LayoutItem* layoutItem =
                static_cast< LayoutItem* >( layout.itemAt( i ) );

            painter->save();

            drawCell( painter, layoutItem->icon(),
                layoutItem->text(), layoutItem->geometry() );

            painter->restore();
        }
    }
}

void QwtPlotTracker::drawCell( QPainter* painter,
    const QwtGraphic& icon, const QwtText& text, const QRect& rect ) const
{
    const int m = m_data->itemMargin;

    const QRect r = rect.adjusted( m, m, -m, -m );

    painter->setClipRect( r, Qt::IntersectClip );

    int titleOff = 0;

    if ( !icon.isEmpty() )
    {
        QRectF iconRect( r.topLeft(), icon.defaultSize() );

        iconRect.moveCenter(
            QPoint( iconRect.center().x(), rect.center().y() ) );

        icon.render( painter, iconRect, Qt::KeepAspectRatio );

        titleOff += iconRect.width() + m_data->itemSpacing;
    }

    if ( !text.isEmpty() )
    {
        painter->setPen( trackerPen() );
        painter->setFont( trackerFont() );

        const QRect textRect = r.adjusted( titleOff, 0, 0, 0 );
        text.draw( painter, textRect );
    }
}

void QwtPlotTracker::setTitlePen( const QPen& pen )
{
    m_data->titlePen = pen;
}

QPen QwtPlotTracker::titlePen() const
{
    return m_data->titlePen;
}

void QwtPlotTracker::setTitleFont( const QFont& font )
{
    m_data->titleFont = font;
}

QFont QwtPlotTracker::titleFont() const
{
    return m_data->titleFont;
}

QRegion QwtPlotTracker::trackerMask() const
{
    const auto pos = trackerPosition();

    Layout& layout = m_data->layout;

    layout.updateItems( this, pos );

    const QSize size = m_data->layout.sizeHint();

    int h = 0;
    if ( !titleAt( pos ).isEmpty() )
    {
        h = QFontMetricsF( titleFont() ).height();
        h += 2 * m_data->itemMargin;
    }

    const QRect rect = trackerRect( QSize( size.width(), size.height() + h ) );

    const QRect layoutRect( rect.x(), rect.y() + h, rect.width(), rect.height() - h );
    layout.setGeometry( layoutRect );

    // expanding rect by borderPen/borderRadius. TODO ...
    return rect;
}

QwtText QwtPlotTracker::titleAt( const QPoint& ) const
{
    return QwtText();
}

QwtText QwtPlotTracker::trackerText( const QPoint& pos ) const
{
    return QwtPicker::trackerText( pos );
}

int QwtPlotTracker::heightForWidth(
    const QwtGraphic& icon, const QwtText& text, int width ) const
{
    width -= 2 * m_data->itemMargin;

    if ( text.isEmpty() )
        return icon.height();

    if ( icon.width() > 0 )
        width -= icon.width() + m_data->itemSpacing;

    int h = text.heightForWidth( width, trackerFont() );
    h += 2 * m_data->itemMargin;

    return qMax( icon.height(), h );
}

QSize QwtPlotTracker::minimumSize(
    const QwtGraphic& icon, const QwtText& text ) const
{
    QSize size( 2 * m_data->itemMargin, 2 * m_data->itemMargin );

    int w = 0;
    int h = 0;

    if ( !icon.isNull() )
    {
        w = icon.width();
        h = icon.height();
    }

    if ( !text.isEmpty() )
    {
        const QSizeF sz = text.textSize( trackerFont() );

        w += qwtCeil( sz.width() );
        h = qMax( h, qwtCeil( sz.height() ) );
    }

    if ( icon.width() > 0 && !text.isEmpty() )
        w += m_data->itemSpacing;

    size += QSize( w, h );
    return size;
}

#if QWT_MOC_INCLUDE
#include "moc_qwt_plot_tracker.cpp"
#endif
