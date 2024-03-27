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

class QwtPlotTrackerBox::PrivateData
{
  public:
    QwtTextLabel* titleLabel;
    mutable QwtDynGridLayout* layout;

    QwtPlotTracker* tracker;
};

QwtPlotTrackerBox::QwtPlotTrackerBox( QwtPlotTracker* tracker, QWidget* parent )
    : QWidget( parent )
    , m_data( new PrivateData )
{
    m_data->tracker = tracker;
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

void QwtPlotTrackerBox::setMaxColumns( uint numColums )
{
    m_data->layout->setMaxColumns( numColums );
}

uint QwtPlotTrackerBox::maxColumns() const
{
    return m_data->layout->maxColumns();
}

void QwtPlotTrackerBox::updateBox()
{
    updateTitle();
    updateItems();
}

void QwtPlotTrackerBox::updateTitle()
{
    const QwtText text = m_data->tracker->titleAt( m_data->tracker->position() );

    m_data->titleLabel->setText( text );
    m_data->titleLabel->setVisible( !m_data->titleLabel->text().isEmpty() );
}

QList< QwtPlotItem* > QwtPlotTrackerBox::trackedItems() const
{
    const QwtPlot* plot = m_data->tracker->plot();
    if ( plot )
        return plot->itemList();

    return QList< QwtPlotItem* >();
}

void QwtPlotTrackerBox::updateItems()
{
    const QwtPlotItemList items = trackedItems();
    if ( items.isEmpty() )
    {
        shrinkLayout( 0 );
        return;
    }

    int index = 0;

    double pos[ QwtAxis::AxisPositions ];

    {
        using namespace QwtAxis;

        const QPoint trackerPos = m_data->tracker->position();

        const QwtPlot* plot = m_data->tracker->plot();

        pos[ YLeft ] = plot->canvasMap( YLeft ).invTransform( trackerPos.y() );
        pos[ YRight ] = plot->canvasMap( YRight ).invTransform( trackerPos.y() );
        pos[ XBottom ] = plot->canvasMap( XBottom ).invTransform( trackerPos.x() );
        pos[ XTop ] = plot->canvasMap( XTop ).invTransform( trackerPos.x() );
    }

    for ( QwtPlotItemIterator it = items.begin(); it != items.end(); ++it )
    {
        QwtDynGridLayout* layout = m_data->layout;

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

    shrinkLayout( index );
}

QWidget* QwtPlotTrackerBox::updateCell(
    const QwtPlotItem* plotItem, const QPointF& pos, QWidget* cellWidget ) const
{
    const QwtText label = m_data->tracker->infoAt( plotItem, pos );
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

void QwtPlotTrackerBox::shrinkLayout( int count )
{
    for ( int i = m_data->layout->count() - 1; i >= count; i-- )
    {
        auto item = m_data->layout->takeAt( i );

        delete item->widget();
        delete item;
    }
}

#if QWT_MOC_INCLUDE
#include "moc_qwt_plot_trackerbox.cpp"
#endif
