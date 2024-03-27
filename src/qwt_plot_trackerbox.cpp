/******************************************************************************
 * Qwt Widget Library
 * Copyright (C) 1997   Josef Wilgen
 * Copyright (C) 2002   Uwe Rathmann
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the Qwt License, Version 1.0
 *****************************************************************************/

#include "qwt_plot_trackerbox.h"
#include "qwt_graphic.h"
#include "qwt_text.h"
#include "qwt_math.h"
#include "qwt_dyngrid_layout.h"
#include "qwt_text_label.h"
#include "qwt_plot_tracker.h"
#include "qwt_plot.h"
#include "qwt_scale_map.h"
#include "qwt_legend_label.h"

#include <qpixmap.h>
#include <qevent.h>

static void qwtShrinkLayout( QLayout* layout, int count )
{
    for ( int i = layout->count() - 1; i >= count; i-- )
    {
        auto item = layout->takeAt( i );

        delete item->widget();
        delete item;
    }
}

class QwtPlotTrackerBox::PrivateData
{
  public:
    PrivateData()
        : borderRadius( 0.0 )
        , borderPen( Qt::NoPen )
        , trackerPos( -1, -1 )
    {
    }

    double borderRadius;
    QPen borderPen;

    QwtTextLabel* titleLabel;
    mutable QwtDynGridLayout* layout;

    QPoint trackerPos;
};

QwtPlotTrackerBox::QwtPlotTrackerBox( QWidget* parent )
    : QWidget( parent )
    , m_data( new PrivateData )
{
    setAttribute( Qt::WA_TransparentForMouseEvents, true );

    m_data->trackerPos = QPoint( -1, -1 );
    m_data->layout = new QwtDynGridLayout();
    m_data->layout->setMaxColumns( 2 );

    m_data->titleLabel = new QwtTextLabel( this );
    m_data->titleLabel->setContentsMargins( 4, 4, 4, 4 );
    m_data->titleLabel->setVisible( false );

    QVBoxLayout* layout = new QVBoxLayout( this );
    layout->addWidget( m_data->titleLabel );
    layout->addLayout( m_data->layout );
}

QwtPlotTrackerBox::~QwtPlotTrackerBox()
{
    delete m_data;
}

void QwtPlotTrackerBox::setBorderRadius( double radius )
{
    radius = qMax( radius, 0.0 );
    if ( radius != m_data->borderRadius )
    {
        m_data->borderRadius = radius;
        // setContentsMargins ...
        updateGeometry();
    }
}

double QwtPlotTrackerBox::borderRadius() const
{
    return m_data->borderRadius;
}

void QwtPlotTrackerBox::setBorderPen( const QPen& pen )
{
    if ( pen != m_data->borderPen )
    {
        m_data->borderPen = pen;
        update();
    }
}

QPen QwtPlotTrackerBox::borderPen() const
{
    return m_data->borderPen;
}

void QwtPlotTrackerBox::setBackgroundBrush( const QBrush& brush )
{
    QPalette pal = palette();
    pal.setBrush( backgroundRole(), brush );

    setPalette( pal );
}

QBrush QwtPlotTrackerBox::backgroundBrush() const
{
    return palette().brush( backgroundRole() );
}

QwtPlot* QwtPlotTrackerBox::plot()
{
    for ( QWidget* w = parentWidget(); w != NULL; w = w->parentWidget() )
    {
        QwtPlot* plot = qobject_cast< QwtPlot* >( w );
        if ( plot )
            return plot;
    }

    return NULL;
}

const QwtPlot* QwtPlotTrackerBox::plot() const
{
    QwtPlotTrackerBox* that = const_cast< QwtPlotTrackerBox* >( this );
    return that->plot();
}

void QwtPlotTrackerBox::setMaxColumns( uint numColums )
{
    m_data->layout->setMaxColumns( numColums );
}

uint QwtPlotTrackerBox::maxColumns() const
{
    return m_data->layout->maxColumns();
}

QPoint QwtPlotTrackerBox::trackerPosition() const
{
    return m_data->trackerPos;
}

void QwtPlotTrackerBox::paintEvent( QPaintEvent* event )
{
    QPainter painter( this );
    painter.setClipRegion( event->region() );

    const QBrush brush = backgroundBrush();
    if ( brush.style() == Qt::NoBrush && m_data->borderPen == Qt::NoPen )
        return;

    painter.setPen( m_data->borderPen );
    painter.setBrush( brush );

    const double radius = m_data->borderRadius;
    if ( radius == 0 )
    {
        painter.drawRect( rect() );
    }
    else
    {
        painter.setRenderHint( QPainter::Antialiasing, true );
        painter.drawRoundedRect( rect(), radius, radius );
    }
}

void QwtPlotTrackerBox::updateBox( const QPoint& pos )
{
    m_data->trackerPos = pos;

    if ( plot() )
    {
        updateTitle();
        updateItems();
    }
}

void QwtPlotTrackerBox::updateTitle()
{
    const QwtText text = titleAt( m_data->trackerPos );

    m_data->titleLabel->setText( text );
    m_data->titleLabel->setVisible( !m_data->titleLabel->text().isEmpty() );
}

QList< QwtPlotItem* > QwtPlotTrackerBox::trackedItems() const
{
    const QwtPlot* plot = this->plot();
    if ( plot )
        return plot->itemList();

    return QList< QwtPlotItem* >();
}

void QwtPlotTrackerBox::updateItems()
{
    const QwtPlotItemList items = trackedItems();
    if ( items.isEmpty() )
    {
        qwtShrinkLayout( m_data->layout, 0 );
        return;
    }

    int index = 0;

    double pos[ QwtAxis::AxisPositions ];

    {
        using namespace QwtAxis;

        const QPoint trackerPos = m_data->trackerPos;

        const QwtPlot* plot = this->plot();

        pos[ YLeft ] = plot->canvasMap( YLeft ).invTransform( trackerPos.y() );
        pos[ YRight ] = plot->canvasMap( YRight ).invTransform( trackerPos.y() );
        pos[ XBottom ] = plot->canvasMap( XBottom ).invTransform( trackerPos.x() );
        pos[ XTop ] = plot->canvasMap( XTop ).invTransform( trackerPos.x() );
    }

    for ( QwtPlotItemIterator it = items.begin(); it != items.end(); ++it )
    {
        QLayout* layout = m_data->layout;

        const QwtPlotItem* plotItem = *it;

        const QPointF trackerPos(
            pos[ plotItem->xAxis() ], pos[ plotItem->yAxis() ] );

        QWidget* oldWidget = nullptr;
        if ( index < layout->count() )
            oldWidget = layout->itemAt( index )->widget();

        QWidget* widget = updateCell( plotItem, trackerPos, oldWidget );

        if ( widget )
        {
            if ( widget != oldWidget )
            {
                if ( oldWidget )
                {
                    QLayoutItem* layoutItem = layout->replaceWidget(
                        oldWidget, widget, Qt::FindDirectChildrenOnly );

                    if ( layoutItem )
                    {
                        delete layoutItem->widget();
                        delete layoutItem;
                    }
                }
                else
                {
                    layout->addWidget( widget );
                }
            }

            index++;
        }
    }

    qwtShrinkLayout( m_data->layout, index );
}

QWidget* QwtPlotTrackerBox::updateCell(
    const QwtPlotItem* plotItem, const QPointF& pos, QWidget* cellWidget ) const
{
    const QwtText label = infoAt( plotItem, pos );
    if ( label.isEmpty() )
        return nullptr;

    const QwtGraphic icon = plotItem->legendIcon( 0, plotItem->legendIconSize() );

    QwtLegendLabel* w = qobject_cast< QwtLegendLabel* >( cellWidget );
    if ( w == nullptr )
        w = new QwtLegendLabel();

    w->setText( label );
    w->setIcon( icon.toPixmap() );

    return w;
}

#if QWT_MOC_INCLUDE
#include "moc_qwt_plot_trackerbox.cpp"
#endif
