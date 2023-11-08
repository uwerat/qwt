/******************************************************************************
 * Qwt Widget Library
 * Copyright (C) 1997   Josef Wilgen
 * Copyright (C) 2002   Uwe Rathmann
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the Qwt License, Version 1.0
 *****************************************************************************/

#include "qwt_plot_curvetracker.h"
#include "qwt_plot.h"
#include "qwt_scale_map.h"
#include "qwt_text.h"
#include "qwt_graphic.h"
#include "qwt_dyngrid_layout.h"
#include "qwt_picker_machine.h"
#include "qwt_painter.h"
#include "qwt_math.h"
#include "qwt_plot_curve.h"

#include <qvariant.h>
#include <qlayoutitem.h>
#include <qpainter.h>

static inline QwtText qwtText( const QList< QVariant >& values )
{
    QwtText text;

    for ( int i = 0; i < values.size(); i++ )
    {
        const QVariant& v = values[i];

        if ( v.canConvert< QwtText >() )
            return qvariant_cast< QwtText >( v );

        if ( v.canConvert< QString >() )
            return qvariant_cast< QString >( v );
    }

    return QwtText();
}

static inline QwtGraphic qwtGraphic( const QList< QVariant >& values )
{
    for ( int i = 0; i < values.size(); i++ )
    {   
        const QVariant& v = values[i];

        if ( v.canConvert< QwtGraphic >() )
            return qvariant_cast< QwtGraphic >( v );
    }

    return QwtGraphic();
}

namespace
{
    class LayoutItem QWT_FINAL : public QLayoutItem
    {
      public:
        LayoutItem( const QwtPlotCurveTracker* );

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

        void setTrackerData( const QList< QVariant >& );
        const QList< QVariant >& trackerData() const;

        void setPlotItem( const QwtPlotItem* );
        const QwtPlotItem* plotItem() const;

      private:
        const QwtPlotCurveTracker* m_tracker;

        const QwtPlotItem* m_plotItem;
        QList< QVariant > m_trackerData;

        QRect m_rect;
    };

    LayoutItem::LayoutItem( const QwtPlotCurveTracker* tracker )
        : m_tracker( tracker )
        , m_plotItem( NULL)
    {
    }

    inline void LayoutItem::setPlotItem( const QwtPlotItem* plotItem )
    {
        m_plotItem = plotItem;
    }

    inline const QwtPlotItem* LayoutItem::plotItem() const
    {
        return m_plotItem;
    }

    inline void LayoutItem::setTrackerData( const QList< QVariant >& trackerData )
    {
        m_trackerData = trackerData;
    }

    inline const QList< QVariant >& LayoutItem::trackerData() const
    {
        return m_trackerData;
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
        return m_tracker->heightForWidth( m_plotItem, m_trackerData, width );
    }

    int LayoutItem::heightForWidth( int width ) const
    {
        return m_tracker->heightForWidth( m_plotItem, m_trackerData, width );
    }

    QSize LayoutItem::maximumSize() const
    {
        return QSize( QLAYOUTSIZE_MAX, QLAYOUTSIZE_MAX );
    }

    QSize LayoutItem::minimumSize() const
    {
        return m_tracker->minimumSize( m_plotItem, m_trackerData );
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

        void updateItems( const QwtPlotCurveTracker* tracker, const QPointF& trackerPosition )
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

                const QList< QVariant > data
                    = tracker->trackerDataAt( plotItem, trackerPos );

                if ( !data.isEmpty() )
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

                    layoutItem->setPlotItem( plotItem );
                    layoutItem->setTrackerData( data );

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

class QwtPlotCurveTracker::PrivateData
{
  public:
    PrivateData()
        : borderRadius( 0 )
        , borderPen( Qt::NoPen )
        , itemMargin( 4 )
        , itemSpacing( 4 )
        , trackerAttributes( PositionInfo )
        , infoMode( ClosestPoint )
    {
    }

    double borderRadius;
    QPen borderPen;
    
    QBrush backgroundBrush;

    QFont titleFont;

    int itemMargin;
    int itemSpacing;

    TrackerAttributes trackerAttributes;
    InfoMode infoMode;
    Layout layout;
};

QwtPlotCurveTracker::QwtPlotCurveTracker( QWidget* canvas )
    : QwtPicker( canvas )
{
    m_data = new PrivateData;

    setStateMachine( new QwtPickerTrackerMachine() );
    setTrackerMode( AlwaysOn );
}

QwtPlotCurveTracker::~QwtPlotCurveTracker()
{
    delete m_data;
}

//! \return Observed plot canvas
QWidget* QwtPlotCurveTracker::canvas()
{
    return parentWidget();
}

//! \return Observed plot canvas
const QWidget* QwtPlotCurveTracker::canvas() const
{
    return parentWidget();
}

//! \return Plot widget, containing the observed plot canvas
QwtPlot* QwtPlotCurveTracker::plot()
{
    QWidget* w = canvas();
    if ( w )
        w = w->parentWidget();

    return qobject_cast< QwtPlot* >( w );
}

//! \return Plot widget, containing the observed plot canvas
const QwtPlot* QwtPlotCurveTracker::plot() const
{
    const QWidget* w = canvas();
    if ( w )
        w = w->parentWidget();

    return qobject_cast< const QwtPlot* >( w );
}

void QwtPlotCurveTracker::setMaxColumns( uint numColums )
{
    m_data->layout.setMaxColumns( numColums );
}

uint QwtPlotCurveTracker::maxColumns() const
{
    return m_data->layout.maxColumns();
}

void QwtPlotCurveTracker::setTrackerAttribute( TrackerAttribute attribute, bool on )
{
    if ( on )
        m_data->trackerAttributes |= attribute;
    else
        m_data->trackerAttributes &= ~attribute;
}

bool QwtPlotCurveTracker::testTrackerAttribute( TrackerAttribute attribute ) const
{
    return m_data->trackerAttributes.testFlag( attribute );
}

void QwtPlotCurveTracker::setInfoMode( InfoMode mode )
{
    m_data->infoMode = mode;
}

QwtPlotCurveTracker::InfoMode QwtPlotCurveTracker::infoMode() const
{
    return m_data->infoMode;
}

void QwtPlotCurveTracker::setBorderRadius( double radius )
{
    m_data->borderRadius = qwtMaxF( 0.0, radius );
}

double QwtPlotCurveTracker::borderRadius() const
{
    return m_data->borderRadius;
}

void QwtPlotCurveTracker::setBorderPen( const QPen& pen )
{
    m_data->borderPen = pen;
}

QPen QwtPlotCurveTracker::borderPen() const
{
    return m_data->borderPen;
}

void QwtPlotCurveTracker::setBackgroundBrush( const QBrush& brush )
{
    m_data->backgroundBrush = brush;
}

QBrush QwtPlotCurveTracker::backgroundBrush() const
{
    return m_data->backgroundBrush;
}

QList< QVariant > QwtPlotCurveTracker::trackerDataAt(
     const QwtPlotItem* plotItem, const QPointF& pos ) const
{
    QList< QVariant > data;

    if ( plotItem )
    {
        const QwtText label = trackerInfoAt( plotItem, pos );
        if ( !label.isEmpty() )
        {
            const QwtGraphic graphic = plotItem->legendIcon( 0, plotItem->legendIconSize() );
            if ( !graphic.isNull() )
                data += QVariant::fromValue( graphic );

            data += QVariant::fromValue( label );
        }
    }

    return data;
}

QwtText QwtPlotCurveTracker::trackerInfoAt(
    const QwtPlotItem* plotItem, const QPointF& pos ) const
{
    if ( plotItem == nullptr || plotItem->rtti() != QwtPlotItem::Rtti_PlotCurve )
        return QwtText();

    auto curve = static_cast< const QwtPlotCurve* >( plotItem );

    const QRectF br = curve->boundingRect();
    if ( br.width() <= 0.0 )
        return QwtText();

    const QwtAxisId xAxis = curve->xAxis();
    const QwtAxisId yAxis = curve->yAxis();

    QString valueString;

    switch( m_data->infoMode )
    {
        case InterpolatedX:
        {
            const double x = curve->interpolatedValueAt( Qt::Vertical, pos.y() );
            if ( qIsNaN( x ) )
                return QwtText();

            valueString = trackerValueText( xAxis, x );
            break;
        }

        case InterpolatedY:
        {
            const double y = curve->interpolatedValueAt( Qt::Horizontal, pos.x() );
            if ( qIsNaN( y ) )
                return QwtText();

            valueString = trackerValueText( yAxis, y );
            break;
        }

        case ClosestPoint:
        default:
        {
            const auto plot = this->plot();

            // searching in paint device coordinates
            const double x = plot->transform( xAxis, pos.x() );
            const double y = plot->transform( yAxis, pos.y() );

            double dist;
            const int index = curve->closestPoint( QPointF( x, y ), &dist );

            const double maxDist = 25.0; // should be adjustable for the user

            if ( index < 0 || dist >= maxDist )
                return QwtText();

            const QPointF curvePos = curve->sample( index );

            valueString = trackerValueText( xAxis, curvePos.x() )
                + ", " + trackerValueText( yAxis, curvePos.y() );
        }
    }

    QwtText info( valueString + ": " + curve->title().text() );
    info.setRenderFlags( Qt::AlignLeft | Qt::AlignVCenter );

    return info;
}

QString QwtPlotCurveTracker::trackerValueText( QwtAxisId axisId, double value ) const
{
    Q_UNUSED( axisId );

    const int precision = 2;
    const int fieldWidth = 1 + 2 + 1 + precision;
    
    return QString( "%1" ).arg( value, fieldWidth, 'f', precision );
}

void QwtPlotCurveTracker::drawTracker( QPainter* painter ) const
{
    const Layout& layout = m_data->layout;

    const QwtText title = this->title();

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

        painter->setPen( trackerPen() );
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

            drawTrackerData( painter, layoutItem->plotItem(),
                layoutItem->trackerData(), layoutItem->geometry() );

            painter->restore();
        }
    }
}

void QwtPlotCurveTracker::drawTrackerData( QPainter* painter,
    const QwtPlotItem* plotItem, const QList< QVariant >& data,
    const QRect& rect ) const
{
    Q_UNUSED( plotItem );

    const int m = m_data->itemMargin;

    const QRect r = rect.adjusted( m, m, -m, -m );

    painter->setClipRect( r, Qt::IntersectClip );

    int titleOff = 0;

    const QwtGraphic graphic = qwtGraphic( data );
    if ( !graphic.isEmpty() )
    {
        QRectF iconRect( r.topLeft(), graphic.defaultSize() );

        iconRect.moveCenter(
            QPoint( iconRect.center().x(), rect.center().y() ) );

        graphic.render( painter, iconRect, Qt::KeepAspectRatio );

        titleOff += iconRect.width() + m_data->itemSpacing;
    }

    const QwtText text = qwtText( data );
    if ( !text.isEmpty() )
    {
        painter->setPen( trackerPen() );
        painter->setFont( trackerFont() );

        const QRect textRect = r.adjusted( titleOff, 0, 0, 0 );
        text.draw( painter, textRect );
    }
}

void QwtPlotCurveTracker::setTitleFont( const QFont& font )
{
    m_data->titleFont = font;
}

QFont QwtPlotCurveTracker::titleFont() const
{
    return m_data->titleFont;
}

QRegion QwtPlotCurveTracker::trackerMask() const
{
    Layout& layout = m_data->layout;

    layout.updateItems( this, trackerPosition() );

    const QSize size = m_data->layout.sizeHint();

    int h = 0;
    if ( !title().isEmpty() )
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

QwtText QwtPlotCurveTracker::title() const
{
    return QwtText();
}

QwtText QwtPlotCurveTracker::trackerText( const QPoint& pos ) const
{
    return QwtPicker::trackerText( pos );
}

int QwtPlotCurveTracker::heightForWidth( const QwtPlotItem* plotItem,
    const QList< QVariant >& data, int width ) const
{
    Q_UNUSED( plotItem );

    width -= 2 * m_data->itemMargin;

    const QwtGraphic graphic = qwtGraphic( data );
    const QwtText text = qwtText( data );

    if ( text.isEmpty() )
        return graphic.height();

    if ( graphic.width() > 0 )
        width -= graphic.width() + m_data->itemSpacing;

    int h = text.heightForWidth( width, trackerFont() );
    h += 2 * m_data->itemMargin;

    return qMax( graphic.height(), h );
}

QSize QwtPlotCurveTracker::minimumSize( const QwtPlotItem* plotItem,
    const QList< QVariant >& data ) const
{
    Q_UNUSED( plotItem );

    QSize size( 2 * m_data->itemMargin, 2 * m_data->itemMargin );

    const QwtGraphic graphic = qwtGraphic( data );
    const QwtText text = qwtText( data );

    int w = 0;
    int h = 0;

    if ( !graphic.isNull() )
    {
        w = graphic.width();
        h = graphic.height();
    }

    if ( !text.isEmpty() )
    {
        const QSizeF sz = text.textSize( trackerFont() );

        w += qwtCeil( sz.width() );
        h = qMax( h, qwtCeil( sz.height() ) );
    }

    if ( graphic.width() > 0 && !text.isEmpty() )
        w += m_data->itemSpacing;

    size += QSize( w, h );
    return size;
}

#if QWT_MOC_INCLUDE
#include "moc_qwt_plot_curvetracker.cpp"
#endif
