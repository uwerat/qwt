/******************************************************************************
 * Qwt Widget Library
 * Copyright (C) 1997   Josef Wilgen
 * Copyright (C) 2002   Uwe Rathmann
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the Qwt License, Version 1.0
 *****************************************************************************/

#include "qwt_utils.h"
#include <qapplication.h>
#include <qevent.h>
#include <qfont.h>

#define QWT_GLOBAL_STRUT

#if QT_VERSION >= 0x060000 || !QT_DEPRECATED_SINCE(5, 15)
    #undef QWT_GLOBAL_STRUT
#endif

QSize qwtExpandedToGlobalStrut( const QSize& size )
{
#ifdef QWT_GLOBAL_STRUT
    return size.expandedTo( QApplication::globalStrut() );
#else
    return size;
#endif
}

QPoint qwtWheelPosition( const QWheelEvent* event )
{       
#if QT_VERSION < QT_VERSION_CHECK(5, 14, 0)
    return event->pos();
#else
    return event->position().toPoint();
#endif
}

int qwtWheelDelta( const QWheelEvent* event )
{
#if QT_VERSION < QT_VERSION_CHECK(5, 14, 0)
    return event->delta();
#else
    const QPoint delta = event->angleDelta();
    return ( qAbs( delta.x() ) > qAbs( delta.y() ) )
        ? delta.x() : delta.y();
#endif
}

QFont qwtResolvedFont( const QFont& font )
{
    auto resolvedFont = font;

#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    resolvedFont.setResolveMask( QFont::AllPropertiesResolved );
#else
    resolvedFont.resolve( QFont::AllPropertiesResolved );
#endif

    return resolvedFont;
}

