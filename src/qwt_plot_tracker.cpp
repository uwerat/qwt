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

namespace
{
    class InfoArea : public QWidget
    {
      public:
        InfoArea( QWidget* parent = NULL );

        void setContent( QWidget* );
        QWidget* content() const;

        void setBorderRadius( double );
        double borderRadius() const;

        void setBorderPen( const QPen& );
        QPen borderPen() const;

        void setBackgroundBrush( const QBrush& );
        QBrush backgroundBrush() const;

        virtual QSize sizeHint() const QWT_OVERRIDE;

      protected:
        virtual void paintEvent( QPaintEvent* ) QWT_OVERRIDE;
        virtual void resizeEvent( QResizeEvent* ) QWT_OVERRIDE;

      private:
        double m_borderRadius;
        QPen m_borderPen;
    };

    InfoArea::InfoArea( QWidget* parent )
        : QWidget( parent )
        , m_borderRadius( 0.0 )
        , m_borderPen( Qt::NoPen )
    {
        setAttribute( Qt::WA_TransparentForMouseEvents, true );
    }

    void InfoArea::setContent( QWidget* widget )
    {
        if ( widget != content() )
        {
            delete content();
            widget->setParent( this );
        }

        updateGeometry();
    }

    QWidget* InfoArea::content() const
    {
        return findChild< QWidget* >();
    }

    void InfoArea::setBorderRadius( double radius )
    {
        radius = qMax( radius, 0.0 );
        if ( radius != m_borderRadius )
        {
            m_borderRadius = radius;
            // setContentsMargins ...
            updateGeometry();
        }
    }

    double InfoArea::borderRadius() const
    {
        return m_borderRadius;
    }

    void InfoArea::setBorderPen( const QPen& pen )
    {
        if ( pen != m_borderPen )
        {
            m_borderPen = pen;
            update();
        }
    }

    QPen InfoArea::borderPen() const
    {
        return m_borderPen;
    }

    void InfoArea::setBackgroundBrush( const QBrush& brush )
    {
        QPalette pal = palette();
        pal.setBrush( backgroundRole(), brush );

        setPalette( pal );
    }

    QBrush InfoArea::backgroundBrush() const
    {
        return palette().brush( backgroundRole() );
    }

    QSize InfoArea::sizeHint() const
    {
        QSize hint;

        QWidget* box = content();
        if ( box )
        {
            hint = box->sizeHint();
            if ( !hint.isEmpty() )
            {
                const QMargins m = contentsMargins();
                hint.rwidth() += m.left() + m.right();
                hint.rheight() += m.top() + m.bottom();
            }
        }

        return hint;
    }

    void InfoArea::resizeEvent( QResizeEvent* )
    {
        QWidget* box = content();
        if ( box )
            box->setGeometry( contentsRect() );
    }

    void InfoArea::paintEvent( QPaintEvent* event )
    {
        QPainter painter( this );
        painter.setClipRegion( event->region() );

        const QBrush brush = backgroundBrush();
        if ( brush.style() == Qt::NoBrush && m_borderPen == Qt::NoPen )
            return;

        painter.setPen( m_borderPen );
        painter.setBrush( brush );

        if ( m_borderRadius == 0 )
        {
            painter.drawRect( rect() );
        }
        else
        {
            painter.setRenderHint( QPainter::Antialiasing, true );
            painter.drawRoundedRect( rect(), m_borderRadius, m_borderRadius );
        }
    }
}

class QwtPlotTracker::PrivateData
{
  public:
    PrivateData()
        : enabled( false )
        , active( false )
        , mouseTracking( -1 )
    {
    }

    bool enabled;
    bool active;

    Qt::MouseButtons activationButtons;
    int mouseTracking;

    CrossHairOverlay* crossHair;
    InfoArea* infoArea;
};

QwtPlotTracker::QwtPlotTracker( QWidget* parent ):
    QObject( parent )
{
    m_data = new PrivateData;

    m_data->crossHair = new CrossHairOverlay( NULL ); // NULL -> no extra event filter
    m_data->crossHair->setObjectName( "CrossHair" );

    m_data->infoArea = new InfoArea( NULL );
    m_data->infoArea->setObjectName( "InfoArea" );

#if 1
    setInfoWidget( new QwtPlotCurveTrackerBox() );
#endif

    if ( parent )
        setEnabled( true );
}

QwtPlotTracker::~QwtPlotTracker()
{
    setMouseTracking( false );

    delete m_data->crossHair;
    delete m_data->infoArea;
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

void QwtPlotTracker::setInfoWidget( QWidget* infoBox )
{
    m_data->infoArea->setContent( infoBox );

#if 1
    if ( infoBox )
    {
        connect( this, SIGNAL(tracked(const QPoint&)),
            infoBox, SLOT(updateBox(const QPoint&)) );
    }
#endif
    updateDisplay();
}

QWidget* QwtPlotTracker::infoWidget()
{
    return m_data->infoArea->content();
}

const QWidget* QwtPlotTracker::infoWidget() const
{
    return m_data->infoArea->content();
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
        infoSize = m_data->infoArea->sizeHint();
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

    QWidget* area = m_data->infoArea;

    if ( !infoSize.isEmpty() )
    {
        area->setParent( w );
        area->show();

        const QRect rect = qwtAlignedRect(
            w->contentsRect(), position(), infoSize );

        area->setGeometry( rect );
    }
    else
    {
        area->setParent( NULL );
    }
}

void QwtPlotTracker::setBorderRadius( double radius )
{
    m_data->infoArea->setBorderRadius( radius );
}

double QwtPlotTracker::borderRadius() const
{
    return m_data->infoArea->borderRadius();
}

void QwtPlotTracker::setBorderPen( const QPen& pen )
{
    m_data->infoArea->setBorderPen( pen );
}

QPen QwtPlotTracker::borderPen() const
{
    return m_data->infoArea->borderPen();
}

void QwtPlotTracker::setBackgroundBrush( const QBrush& brush )
{
    m_data->infoArea->setBackgroundBrush( brush );
}

QBrush QwtPlotTracker::backgroundBrush() const
{
    return m_data->infoArea->backgroundBrush();
}

#if QWT_MOC_INCLUDE
#include "moc_qwt_plot_tracker.cpp"
#endif
