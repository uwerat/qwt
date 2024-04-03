/******************************************************************************
 * Qwt Widget Library
 * Copyright (C) 1997   Josef Wilgen
 * Copyright (C) 2002   Uwe Rathmann
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the Qwt License, Version 1.0
 *****************************************************************************/

#include "qwt_plot_tracker.h"
#include "qwt_painter.h"
#include "qwt_widget_overlay.h"
#include "qwt_plot.h"
#include "qwt_plot_curvetrackerbox.h"

#include <qevent.h>
#include <qpainter.h>
#include <qcursor.h>
#include <qmath.h>
#include <qmath.h>
#include <qpointer.h>

static inline QRect qwtAlignedRect( const QRect& outerRect,
    const QPoint& pos,  const QSize& size )
{
    const int margin = 5;

    const QRect br = outerRect.adjusted( margin, margin, -margin, -margin );

    const int x = pos.x() + margin;
    const int y = pos.y() - size.height() - margin;

    QRect r( x, y, size.width(), size.height() );

    r.moveRight( qMin( r.right(), br.right() ) );
    r.moveLeft( qMax( r.left(), br.left() ) );
    r.moveBottom( qMin( r.bottom(), br.bottom() ) );
    r.moveTop( qMax( r.top(), br.top() ) );

    return r;
}

namespace
{
    class CrossHairOverlay QWT_FINAL : public QwtWidgetOverlay
    {
      public:
        CrossHairOverlay( QWidget * = NULL );

        inline bool isDisplayable() const
            { return m_orientations && m_pen.style() != Qt::NoPen; }
        
        void setOrientations( Qt::Orientations );
        inline Qt::Orientations orientations() const { return m_orientations; }

        void setPen( const QPen& );
        inline QPen pen() const { return m_pen; }

      protected:
        virtual QRegion maskHint() const QWT_OVERRIDE;
        void drawOverlay( QPainter* ) const QWT_OVERRIDE;

      private:
        Qt::Orientations m_orientations;
        QPen m_pen;
    };

    CrossHairOverlay::CrossHairOverlay( QWidget* widget )
        : QwtWidgetOverlay( widget )
        , m_orientations( Qt::Horizontal | Qt::Vertical )
    {
        setMaskMode( QwtWidgetOverlay::MaskHint );
    }

    void CrossHairOverlay::setOrientations( Qt::Orientations orientations )
    {
        if ( orientations != m_orientations )
        {
            m_orientations = orientations;
            update();
        }
    }

    void CrossHairOverlay::setPen( const QPen& pen )
    {
        if ( pen != m_pen )
        {
            m_pen = pen;
            update();
        }
    }

    void CrossHairOverlay::drawOverlay( QPainter* painter ) const
    {
        const QRect r = rect();
        const QPoint pos = mapFromGlobal( QCursor::pos() );

        painter->setPen( m_pen );

        if ( m_orientations & Qt::Horizontal )
            painter->drawLine( r.left(), pos.y(), r.right(), pos.y() );

        if ( m_orientations & Qt::Vertical )
            painter->drawLine( pos.x(), r.top(), pos.x(), r.bottom() );
    }

    QRegion CrossHairOverlay::maskHint() const
    {
        const QRect r = rect();
        const QPoint pos = mapFromGlobal( QCursor::pos() );

        int extent = qCeil( m_pen.widthF()
            * QwtPainter::devicePixelRatio( parentWidget() ) );

        extent = qMax( extent, 1 );

        QRegion region;

        if ( m_orientations & Qt::Horizontal )
            region += QRect( r.left(), pos.y() - extent / 2, r.right(), extent );

        if ( m_orientations & Qt::Vertical )
            region += QRect( pos.x() - extent / 2, r.top(), extent, r.bottom() );

        return region;
    }
}

class QwtPlotTracker::PrivateData
{
  public:
    PrivateData()
        : enabled( false )
        , active( false )
        , autoDelete( true )
        , mouseTracking( -1 )
    {
    }

    bool enabled;
    bool active;
    bool autoDelete;

    Qt::MouseButtons activationButtons;
    int mouseTracking;

    CrossHairOverlay* crossHair;
    QPointer<QWidget> trackerBox;
};

QwtPlotTracker::QwtPlotTracker( QWidget* parent ):
    QObject( parent )
{
    m_data = new PrivateData;

    m_data->crossHair = new CrossHairOverlay( NULL ); // NULL -> no extra event filter
    m_data->crossHair->setObjectName( "CrossHair" );

#if 1
    setTrackerBox( new QwtPlotCurveTrackerBox() );
#endif

    if ( parent )
        setEnabled( true );
}

QwtPlotTracker::~QwtPlotTracker()
{
    setMouseTracking( false );

    if ( m_data->autoDelete )
        delete m_data->trackerBox;

    delete m_data->crossHair;
    delete m_data;
}

QWidget* QwtPlotTracker::canvas()
{
    QObject* obj = parent();
    if ( obj && obj->isWidgetType() )
        return static_cast< QWidget* >( obj );

    return NULL;
}

const QWidget* QwtPlotTracker::canvas() const
{
    QObject* obj = parent();
    if ( obj && obj->isWidgetType() )
        return static_cast< const QWidget* >( obj );

    return NULL;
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

void QwtPlotTracker::setTrackerBox( QWidget* trackerBox, bool autoDelete )
{
    m_data->trackerBox = trackerBox;
    m_data->autoDelete = autoDelete;

#if 1
    if ( trackerBox )
    {
        connect( this, SIGNAL(tracked(const QPoint&)),
            trackerBox, SLOT(updateBox(const QPoint&)) );
    }
#endif
    updateDisplay();
}

QWidget* QwtPlotTracker::trackerBox()
{
    return m_data->trackerBox;
}

const QWidget* QwtPlotTracker::trackerBox() const
{
    return m_data->trackerBox;
}

void QwtPlotTracker::setCrossHair( Qt::Orientations orientations )
{
    m_data->crossHair->setOrientations( orientations );
}

Qt::Orientations QwtPlotTracker::crossHair() const
{
    return m_data->crossHair->orientations();
}

void QwtPlotTracker::setActivationButtons( Qt::MouseButtons buttons )
{
    if ( m_data->activationButtons != buttons )
    {
        m_data->activationButtons = buttons;
        setMouseTracking( buttons == Qt::NoButton );
    }
}

Qt::MouseButtons QwtPlotTracker::activationButtons() const
{
    return m_data->activationButtons;
}

void QwtPlotTracker::setEnabled( bool enabled )
{
    if ( m_data->enabled != enabled )
    {
        m_data->enabled = enabled;

        QWidget* w = canvas();
        if ( w )
        {
            if ( enabled )
                w->installEventFilter( this );
            else
                w->removeEventFilter( this );
        }

        if ( !enabled )
            setActive( false );

        updateDisplay();
    }
}

bool QwtPlotTracker::isEnabled() const
{
    return m_data->enabled;
}

void QwtPlotTracker::setCrossHairPen( const QPen& pen )
{
    if ( pen != m_data->crossHair->pen() )
    {
        m_data->crossHair->setPen( pen );
        updateDisplay();
    }
}

QPen QwtPlotTracker::crossHairPen() const
{
    return m_data->crossHair->pen();
}

QPoint QwtPlotTracker::position() const
{
    if ( isActive() && canvas() )
        return canvas()->mapFromGlobal( QCursor::pos() );

    return QPoint( -1, -1 );
}

bool QwtPlotTracker::event( QEvent* event )
{
    switch( static_cast< int >( event->type() ) )
    {
        case QEvent::ParentAboutToChange:
        {
            setMouseTracking( false );
            setEnabled( false );

            break;
        }
        case QEvent::ParentChange:
        {
            QWidget* w = canvas();
            if ( w )
                setEnabled( true );

            break;
        }
    }

    return QObject::event( event );
}

bool QwtPlotTracker::eventFilter( QObject* object, QEvent* event )
{
    if ( object && object == canvas() )
    {
        switch ( static_cast< int >( event->type() ) )
        {
            case QEvent::Resize:
            {
                updateDisplay();
                break;
            }
            case QEvent::Enter:
            {
                if ( activationButtons() == Qt::NoButton )
                {
                    setMouseTracking( true );
                    setActive( true );
                }

                break;
            }
            case QEvent::Leave:
            {
                setMouseTracking( false );
                setActive( false );

                break;
            }
            case QEvent::MouseButtonPress:
            {
                const QMouseEvent* mouseEvent
                    = static_cast< const QMouseEvent* >( event );

                if ( mouseEvent->buttons() == activationButtons() )
                    setActive( true );

                break;
            }
            case QEvent::MouseButtonRelease:
            {
                if ( m_data->activationButtons )
                    setActive( false );

                break;
            }
            case QEvent::MouseMove:
            {
                if ( isActive() )
                {
                    Q_EMIT tracked( position() );
                    updateDisplay();
                }

                break;
            }
            case QEvent::LayoutRequest:
            {
                if ( isActive() )
                    updateDisplay();

                break;
            }
            case QEvent::ParentChange:
            {
                if ( parent() )
                {
                    // TODO ...
                }
                else
                {
                    setActive( false );
                }


                break;
            }
        }
    }
    return false;
}

void QwtPlotTracker::setActive( bool on )
{
    if ( on != m_data->active )
    {
        m_data->active = on;

        Q_EMIT activated( on );

        if ( on )
            Q_EMIT tracked( position() );

        updateDisplay();
    }
}

bool QwtPlotTracker::isActive() const
{
    return m_data->active;
}

void QwtPlotTracker::setMouseTracking( bool enable )
{
    QWidget* widget = canvas();
    if ( !widget )
        return;

    if ( enable )
    {
        m_data->mouseTracking = widget->hasMouseTracking() ? 1 : 0;
        widget->setMouseTracking( true );
    }
    else
    {
        if ( m_data->mouseTracking >= 0 )
        {
            widget->setMouseTracking( m_data->mouseTracking );
            m_data->mouseTracking = -1;
        }
    }
}

void QwtPlotTracker::updateDisplay()
{
    QWidget* w = canvas();

    if ( w == NULL )
        return;

    bool showCrossHair = false;
    QSize infoSize;

    if ( isActive() )
    {
        showCrossHair = m_data->crossHair->isDisplayable();
        infoSize = m_data->trackerBox->sizeHint();
    }

    CrossHairOverlay* crossHair = m_data->crossHair;

    if ( showCrossHair )
    {
        crossHair->setParent( w );
        crossHair->resize( w->size() );
        crossHair->updateOverlay();
    }
    else
    {
        crossHair->setParent( NULL );
    }

    QWidget* trackerBox = m_data->trackerBox;

    if ( !infoSize.isEmpty() )
    {
        trackerBox->setParent( w );
        trackerBox->show();

        const QRect rect = qwtAlignedRect(
            w->contentsRect(), position(), infoSize );

        trackerBox->setGeometry( rect );
    }
    else
    {
        trackerBox->setParent( NULL );
    }
}

#if QWT_MOC_INCLUDE
#include "moc_qwt_plot_tracker.cpp"
#endif
