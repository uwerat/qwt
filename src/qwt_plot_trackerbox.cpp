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

#include <qpainter.h>
#include <qevent.h>

namespace
{
    class QWT_EXPORT CellWidget : public QWidget
    {
        Q_OBJECT

      public:
        CellWidget( QWidget* parent = NULL );
        virtual ~CellWidget();

        void setSpacing( int );
        int spacing() const;

        // QPixmap ???
        void setIcon( const QwtGraphic& );
        const QwtGraphic& icon() const;

        void setText( const QwtText& );
        const QwtText& text() const;

        virtual QSize sizeHint() const QWT_OVERRIDE;
        virtual int heightForWidth( int ) const QWT_OVERRIDE;

      protected:
        virtual void paintEvent( QPaintEvent* ) QWT_OVERRIDE;

      private:
        QSize sizeConstraint( const QSize& ) const;

        class PrivateData;
        PrivateData* m_data;
    };

    class CellWidget::PrivateData
    {
      public:
        PrivateData()
            : spacing( 4 )
        {
        }

        QwtGraphic icon;
        QwtText text;

        int spacing;
    };

    CellWidget::CellWidget( QWidget* parent )
        : QWidget( parent )
        , m_data ( new PrivateData() )
    {
        QSizePolicy policy( QSizePolicy::MinimumExpanding, QSizePolicy::Fixed );
        policy.setHeightForWidth( true );

        setSizePolicy( policy );
        setContentsMargins( 4, 4, 4, 4 );
    }

    CellWidget::~CellWidget()
    {
        delete m_data;
    }

#if 0
    void CellWidget::setSpacing( int spacing )
    {
        spacing = qMax( spacing, 0 );
        if ( m_data->spacing != spacing )
        {
            m_data->spacing = spacing;
            updateGeometry();
        }
    }

    int CellWidget::spacing() const
    {
        return m_data->spacing;
    }
#endif

    void CellWidget::setIcon( const QwtGraphic& icon )
    {
        m_data->icon = icon;
        updateGeometry();
    }

    const QwtGraphic& CellWidget::icon() const
    {
        return m_data->icon;
    }

    void CellWidget::setText( const QwtText& text )
    {
        m_data->text = text;
        updateGeometry();
    }

    const QwtText& CellWidget::text() const
    {
        return m_data->text;
    }

    QSize CellWidget::sizeHint() const
    {
        return sizeConstraint( QSize( -1, -1 ) );
    }

    int CellWidget::heightForWidth( int width ) const
    {
        return sizeConstraint( QSize( width, -1 ) ).height();
    }

    QSize CellWidget::sizeConstraint( const QSize& constraint ) const
    {
        if ( !constraint.isEmpty() )
            return constraint;

        const QMargins margins = contentsMargins();

        QSize hint = constraint;

        if ( constraint.width() > 0.0 ) // heightForWidth
        {
            int textHeight = 0;

            if ( !text().isEmpty() )
            {
                int width = constraint.width();
                width -= margins.left() + margins.right();

                if ( icon().width() > 0 )
                    width -= icon().width() + m_data->spacing;

                textHeight = text().heightForWidth( width, font() );
            }

            hint.rheight() = qMax( icon().height(), textHeight );
        }
        else
        {
            const QSizeF textSize = text().textSize( font() );
            const QSizeF iconSize = icon().defaultSize();

            double width = iconSize.width() + textSize.width();
            if ( iconSize.width() > 0 && textSize.width() > 0 )
                width += m_data->spacing;

            const double height = qMax( iconSize.height(), textSize.height() );

            hint.rwidth() = qwtCeil( width );
            hint.rheight() = qwtCeil( height );
        }

        if ( hint.width() > 0 )
            hint.rwidth() += margins.top() + margins.bottom();

        if ( hint.height() > 0 )
            hint.rheight() += margins.top() + margins.bottom();


        return hint;
    }

    void CellWidget::paintEvent( QPaintEvent* event )
    {
        QPainter painter( this );
        painter.setClipRegion( event->region() );

        QRect rect = contentsRect();

        if ( !icon().isEmpty() )
        {
            QRectF r( rect.topLeft(), icon().defaultSize() );
            r.moveCenter( QPoint( r.center().x(), rect.center().y() ) );

            icon().render( &painter, r, Qt::KeepAspectRatio );

            rect.setLeft( rect.left() + r.width() + m_data->spacing );
        }

        if ( !text().isEmpty() )
        {
            painter.setFont( font() );
            text().draw( &painter, rect );
        }
    }
}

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

void QwtPlotTrackerBox::updateItems()
{
    const QwtPlot* plot = m_data->tracker->plot();
    if ( plot == NULL )
    {
        shrinkItems( 0 );
        return;
    }

    int index = 0;

    double pos[ QwtAxis::AxisPositions ];

    {
        using namespace QwtAxis;

        const QPoint trackerPos = m_data->tracker->position();

        pos[ YLeft ] = plot->canvasMap( YLeft ).invTransform( trackerPos.y() );
        pos[ YRight ] = plot->canvasMap( YRight ).invTransform( trackerPos.y() );
        pos[ XBottom ] = plot->canvasMap( XBottom ).invTransform( trackerPos.x() );
        pos[ XTop ] = plot->canvasMap( XTop ).invTransform( trackerPos.x() );
    }

    const QwtPlotItemList& items = plot->itemList();
    for ( QwtPlotItemIterator it = items.begin(); it != items.end(); ++it )
    {
        const QwtPlotItem* plotItem = *it;

        const QPointF trackerPos(
            pos[ plotItem->xAxis() ], pos[ plotItem->yAxis() ] );

        const QwtText label = m_data->tracker->infoAt( plotItem, trackerPos );

        if ( !label.isEmpty() )
        {
            CellWidget* cellWidget = nullptr;
            if ( index < m_data->layout->count() )
            {
                cellWidget = qobject_cast< CellWidget* >(
                    m_data->layout->itemAt( index )->widget() );
            }
            else
            {
                cellWidget = new CellWidget( this );
                m_data->layout->addWidget( cellWidget );
            }

            cellWidget->setText( label );

            const QwtGraphic icon = plotItem->legendIcon(
                0, plotItem->legendIconSize() );

            cellWidget->setIcon( icon );

            index++;
        }
    }

    shrinkItems( index );
}

void QwtPlotTrackerBox::shrinkItems( int count )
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
#include "qwt_plot_trackerbox.moc"
#endif
