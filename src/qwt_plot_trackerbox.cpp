/******************************************************************************
 * Qwt Widget Library
 * Copyright (C) 1997   Josef Wilgen
 * Copyright (C) 2002   Uwe Rathmann
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the Qwt License, Version 1.0
 *****************************************************************************/

#include "qwt_plot_trackerbox.h"
#include "qwt_plot.h"
#include "qwt_text_label.h"
#include "qwt_legend_label.h"
#include "qwt_graphic.h"
#include "qwt_text.h"
#include "qwt_math.h"

#include <qpixmap.h>
#include <qevent.h>
#include <qgridlayout.h>

static inline void qwtShrinkLayout( QLayout* layout, int count )
{
    for ( int i = layout->count() - 1; i >= count; i-- )
    {
        auto item = layout->takeAt( i );

        delete item->widget();
        delete item;
    }
}

static inline void qwtReplaceWidget( QLayout* layout,
    QWidget* oldWidget, QWidget* newWidget )
{
    if ( newWidget == NULL || newWidget == oldWidget )
        return;

    if ( oldWidget )
    {
        QLayoutItem* layoutItem = layout->replaceWidget(
            oldWidget, newWidget, Qt::FindDirectChildrenOnly );

        if ( layoutItem )
        {
            delete layoutItem->widget();
            delete layoutItem;
        }
    }
    else
    {
        layout->addWidget( newWidget );
    }
}

static inline QWidget* qwtWidgetAt( QLayout* layout, int index )
{
    if ( index < layout->count() )
        return layout->itemAt( index )->widget();

    return NULL;
}


class QwtPlotTrackerBox::PrivateData
{
  public:
    PrivateData()
        : borderRadius( 0.0 )
        , borderPen( Qt::NoPen )
    {
    }

    double borderRadius;
    QPen borderPen;
};

QwtPlotTrackerBox::QwtPlotTrackerBox( QWidget* parent )
    : QWidget( parent )
    , m_data( new PrivateData )
{
    setAttribute( Qt::WA_TransparentForMouseEvents, true );

    QGridLayout* layout = new QGridLayout( this );
    layout->setDefaultPositioning( 2, Qt::Horizontal );

    QwtTextLabel* titleLabel = new QwtTextLabel();
    titleLabel->setContentsMargins( 4, 4, 4, 4 );
    titleLabel->setVisible( false );

    layout->addWidget( titleLabel, 0, 0, 1, -1 );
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

QList< QwtPlotItem* > QwtPlotTrackerBox::trackedItems() const
{
    const QwtPlot* plot = this->plot();
    if ( plot )
        return plot->itemList();

    return QList< QwtPlotItem* >();
}

void QwtPlotTrackerBox::updateBox( const QPoint& pos )
{
    const QwtPlot* plot = this->plot();
    if ( plot == NULL )
        return;

    int index = 0;

    {
        QWidget* oldWidget = qwtWidgetAt( layout(), index );
        QwtTextLabel* label = qobject_cast< QwtTextLabel* >( oldWidget );

        if ( label )
        {
            label->setText( titleAt( pos ) );
            label->setVisible( !label->text().isEmpty() );

            index++;
        }
    }

    const QwtPlotItemList items = trackedItems();
    for ( QwtPlotItemIterator it = items.begin(); it != items.end(); ++it )
    {
        QWidget* oldWidget = qwtWidgetAt( layout(), index );
        QWidget* widget = updateCell( *it, pos, oldWidget );

        if ( widget )
        {
            qwtReplaceWidget( layout(), oldWidget, widget );
            index++;
        }
    }

    qwtShrinkLayout( layout(), index );
}

QWidget* QwtPlotTrackerBox::updateCell(
    const QwtPlotItem* plotItem, const QPoint& pos, QWidget* cellWidget ) const
{
    const QwtText text = infoAt( plotItem, pos );
    if ( text.isEmpty() )
        return NULL;

    const QwtGraphic icon = plotItem->legendIcon( 0, plotItem->legendIconSize() );

    QwtLegendLabel* label = qobject_cast< QwtLegendLabel* >( cellWidget );
    if ( label == NULL )
        label = new QwtLegendLabel();

    label->setText( text );
    label->setIcon( icon.toPixmap() );

    return label;
}

#if QWT_MOC_INCLUDE
#include "moc_qwt_plot_trackerbox.cpp"
#endif
