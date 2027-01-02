/******************************************************************************
 * Qwt Widget Library
 * Copyright (C) 1997   Josef Wilgen
 * Copyright (C) 2002   Uwe Rathmann
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the Qwt License, Version 1.0
 *****************************************************************************/

#include "qwt_widget_utils.h"
#include "qwt_painter.h"

#include <qapplication.h>
#include <qcolor.h>
#include <qevent.h>
#include <qfont.h>
#include <qimage.h>
#include <qpainter.h>
#include <qpixmap.h>
#include <qpoint.h>
#include <qsize.h>
#include <qstyle.h>
#include <qstyleoption.h>
#include <qwidget.h>

#define QWT_GLOBAL_STRUT

#if QT_VERSION >= 0x060000 || !QT_DEPRECATED_SINCE(5, 15)
    #undef QWT_GLOBAL_STRUT
#endif

namespace QwtWidgetUtils
{
    void drawStyledBackground( QWidget* w, QPainter* painter )
    {
        QStyleOption opt;
        opt.initFrom( w );
        w->style()->drawPrimitive( QStyle::PE_Widget, &opt, painter, w );
    }

    QWidget* backgroundWidget( QWidget* w )
    {
        if ( w->parentWidget() == nullptr )
            return w;

        if ( w->autoFillBackground() )
        {
            const QBrush brush = w->palette().brush( w->backgroundRole() );
            if ( brush.color().alpha() > 0 )
                return w;
        }

        if ( w->testAttribute( Qt::WA_StyledBackground ) )
        {
            QImage image( 1, 1, QImage::Format_ARGB32 );
            image.fill( Qt::transparent );

            QPainter painter( &image );
            painter.translate( -w->rect().center() );
            drawStyledBackground( w, &painter );
            painter.end();

            if ( qAlpha( image.pixel( 0, 0 ) ) != 0 )
                return w;
        }

        return backgroundWidget( w->parentWidget() );
    }

    void fillBackground( QPainter* painter, QWidget* widget,
        const QVector< QRectF >& fillRects )
    {
        if ( fillRects.isEmpty() )
            return;

        QRegion clipRegion;
        if ( painter->hasClipping() )
            clipRegion = painter->transform().map( painter->clipRegion() );
        else
            clipRegion = widget->contentsRect();

        // Try to find out which widget fills
        // the unfilled areas of the styled background

        QWidget* bgWidget = backgroundWidget( widget->parentWidget() );

        for ( const auto& fillRect : fillRects )
        {
            const auto rect = fillRect.toAlignedRect();
            if ( clipRegion.intersects( rect ) )
            {
                QPixmap pm( rect.size() );
                QwtPainter::fillPixmap( bgWidget, pm,
                    widget->mapTo( bgWidget, rect.topLeft() ) );
                painter->drawPixmap( rect, pm );
            }
        }
    }

    QSize expandedToGlobalStrut( const QSize& size )
    {
    #ifdef QWT_GLOBAL_STRUT
        return size.expandedTo( QApplication::globalStrut() );
    #else
        return size;
    #endif
    }

    QPoint wheelPosition( const QWheelEvent* event )
    {
    #if QT_VERSION < QT_VERSION_CHECK(5, 14, 0)
        return event->pos();
    #else
        return event->position().toPoint();
    #endif
    }

    int wheelDelta( const QWheelEvent* event )
    {
    #if QT_VERSION < QT_VERSION_CHECK(5, 14, 0)
        return event->delta();
    #else
        const QPoint delta = event->angleDelta();
        return ( qAbs( delta.x() ) > qAbs( delta.y() ) )
            ? delta.x() : delta.y();
    #endif
    }

    QFont resolvedFont( const QFont& font )
    {
        auto result = font;

    #if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
        result.setResolveMask( QFont::AllPropertiesResolved );
    #else
        result.resolve( QFont::AllPropertiesResolved );
    #endif

        return result;
    }
}
