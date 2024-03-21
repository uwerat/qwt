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
#include "qwt_text_label.h"
#include "qwt_math.h"

#include <qpainter.h>
#include <qevent.h>

namespace
{
    class CellWidget : public QWidget
    {
        Q_OBJECT

      public:
        CellWidget( QWidget* parent = NULL );

        void setSpacing( int );
        int spacing() const;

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

        QwtGraphic m_icon;
        QwtText m_text;

        int m_spacing;
    };

    CellWidget::CellWidget( QWidget* parent )
        : QWidget( parent )
        , m_spacing( 4 )
    {
        QSizePolicy policy( QSizePolicy::MinimumExpanding, QSizePolicy::Fixed );
        policy.setHeightForWidth( true );

        setSizePolicy( policy );
        setContentsMargins( 4, 4, 4, 4 );
    }

#if 0
    void CellWidget::setSpacing( int spacing )
    {
        spacing = qMax( spacing, 0 );
        if ( m_spacing != spacing )
        {
            m_spacing = spacing;
            updateGeometry();
        }
    }

    int CellWidget::spacing() const
    {
        return m_spacing;
    }
#endif

    void CellWidget::setIcon( const QwtGraphic& icon )
    {
        m_icon = icon;
        updateGeometry();
    }

    const QwtGraphic& CellWidget::icon() const
    {
        return m_icon;
    }

    void CellWidget::setText( const QwtText& text )
    {
        m_text = text;
        updateGeometry();
    }

    const QwtText& CellWidget::text() const
    {
        return m_text;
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
                    width -= icon().width() + m_spacing;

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
                width += m_spacing;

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

            rect.setLeft( rect.left() + r.width() + m_spacing );
        }

        if ( !text().isEmpty() )
        {
            painter.setFont( font() );
            text().draw( &painter, rect );
        }
    }
}

namespace
{
    class InfoBox : public QWidget
    {
        Q_OBJECT

      public:
        InfoBox( QwtPlotTracker*, QWidget* parent = NULL );
        QwtTextLabel* titleLabel() const { return m_titleLabel; }

      public Q_SLOTS:
        void updateBox();

      private:
        void updateTitle();

        void updateItems();
        void shrinkItems( int size );

        QwtPlotTracker* m_tracker;

      public:
        QColor m_titleColor;
        QColor m_textColor;

        QwtTextLabel* m_titleLabel;
        mutable QwtDynGridLayout* m_layout;
    };

    InfoBox::InfoBox( QwtPlotTracker* tracker, QWidget* parent )
        : QWidget( parent )
        , m_tracker( tracker )
    {
        setAttribute( Qt::WA_TransparentForMouseEvents, true );

        m_layout = new QwtDynGridLayout();
        m_layout->setMaxColumns( 2 );

        m_titleLabel = new QwtTextLabel( this );
        m_titleLabel->setContentsMargins( 4, 4, 4, 4 );
        m_titleLabel->setVisible( false );

        QVBoxLayout* layout = new QVBoxLayout( this );
        layout->addWidget( m_titleLabel );
        layout->addLayout( m_layout );
    }

    void InfoBox::updateBox()
    {
        updateTitle();
        updateItems();
    }

    void InfoBox::updateTitle()
    {
        QwtText text = m_tracker->titleAt( m_tracker->position() );
        text.setColor( text.usedColor( m_titleColor ) );

        m_titleLabel->setText( text );
        m_titleLabel->setVisible( !m_titleLabel->text().isEmpty() );
    }

    void InfoBox::updateItems()
    {
        const QwtPlot* plot = m_tracker->plot();
        if ( plot == NULL )
        {
            shrinkItems( 0 );
            return;
        }

        int index = 0;

        double pos[ QwtAxis::AxisPositions ];

        {
            using namespace QwtAxis;

            const double x = m_tracker->position().x();
            const double y = m_tracker->position().y();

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

            QwtText label = m_tracker->infoAt( plotItem, trackerPos );
            label.setColor( label.usedColor( m_textColor ) );

            if ( !label.isEmpty() )
            {
                CellWidget* cellWidget = nullptr;
                if ( index < m_layout->count() )
                {
                    cellWidget = qobject_cast< CellWidget* >(
                        m_layout->itemAt( index )->widget() );
                }
                else
                {
                    cellWidget = new CellWidget( this );
                    m_layout->addWidget( cellWidget );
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

    void InfoBox::shrinkItems( int count )
    {
        for ( int i = m_layout->count() - 1; i >= count; i-- )
        {
            auto item = m_layout->takeAt( i );

            delete item->widget();
            delete item;
        }
    }
}

class QwtPlotTracker::PrivateData
{
  public:
    InfoBox* infoBox;
};

QwtPlotTracker::QwtPlotTracker( QWidget* canvas )
    : QwtTracker( canvas )
{
    m_data = new PrivateData;
    m_data->infoBox = new InfoBox( this );

    InfoBox* infoBox = m_data->infoBox;

#if 1
    if ( canvas )
    {
        infoBox->setFont( canvas->font() );
    }
#endif

    setInfoBox( infoBox );

    connect( this, SIGNAL(tracked(const QPoint&)),
        infoBox, SLOT(updateBox()) );
}

QwtPlotTracker::~QwtPlotTracker()
{
    delete m_data;
}

QWidget* QwtPlotTracker::canvas()
{
    return parentWidget();
}

const QWidget* QwtPlotTracker::canvas() const
{
    return parentWidget();
}

QwtPlot* QwtPlotTracker::plot()
{
    QWidget* w = canvas();
    if ( w )
        w = w->parentWidget();

    return qobject_cast< QwtPlot* >( w );
}

const QwtPlot* QwtPlotTracker::plot() const
{
    const QWidget* w = canvas();
    if ( w )
        w = w->parentWidget();

    return qobject_cast< const QwtPlot* >( w );
}

void QwtPlotTracker::setMaxColumns( uint numColums )
{
    m_data->infoBox->m_layout->setMaxColumns( numColums );
}

uint QwtPlotTracker::maxColumns() const
{
    return m_data->infoBox->m_layout->maxColumns();
}

void QwtPlotTracker::setTitleColor( const QColor& color )
{
    if ( color != m_data->infoBox->m_titleColor )
    {
        m_data->infoBox->m_titleColor = color;
    }
}

QColor QwtPlotTracker::titleColor() const
{
    return m_data->infoBox->m_titleColor;
}

void QwtPlotTracker::setTitleFont( const QFont& font )
{
    m_data->infoBox->titleLabel()->setFont( font );
}

QFont QwtPlotTracker::titleFont() const
{
    return m_data->infoBox->titleLabel()->font();
}

void QwtPlotTracker::setTextFont( const QFont& font )
{
    m_data->infoBox->setFont( font );
}

QFont QwtPlotTracker::textFont() const
{
    return m_data->infoBox->font();
}

void QwtPlotTracker::setTextColor( const QColor& color )
{
    if ( color != m_data->infoBox->m_textColor )
    {
        m_data->infoBox->m_textColor = color;
    }
}

QColor QwtPlotTracker::textColor() const
{
    return m_data->infoBox->m_textColor;
}

QwtText QwtPlotTracker::titleAt( const QPoint& ) const
{
    return QwtText();
}

#if QWT_MOC_INCLUDE
#include "moc_qwt_plot_tracker.cpp"
#include "qwt_plot_tracker.moc"
#endif
