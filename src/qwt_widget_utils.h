/******************************************************************************
 * Qwt Widget Library
 * Copyright (C) 1997   Josef Wilgen
 * Copyright (C) 2002   Uwe Rathmann
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the Qwt License, Version 1.0
 *****************************************************************************/

#ifndef QWT_WIDGET_UTILS_H
#define QWT_WIDGET_UTILS_H

#include "qwt_global.h"

#include <qcontainerfwd.h>

QT_FORWARD_DECLARE_CLASS( QSize );
QT_FORWARD_DECLARE_CLASS( QRectF );
QT_FORWARD_DECLARE_CLASS( QPoint );
QT_FORWARD_DECLARE_CLASS( QFont );
QT_FORWARD_DECLARE_CLASS( QWheelEvent );
QT_FORWARD_DECLARE_CLASS( QWidget );
QT_FORWARD_DECLARE_CLASS( QPainter );

namespace QwtWidgetUtils
{
    void drawStyledBackground( QWidget*, QPainter* );
    QWidget* backgroundWidget( QWidget* );
    void fillBackground( QPainter*, QWidget*,
        const QVector< QRectF >& fillRects );

    QSize expandedToGlobalStrut( const QSize& );
    QPoint wheelPosition( const QWheelEvent* );
    int wheelDelta( const QWheelEvent* );
    QFont resolvedFont( const QFont& );
}

#endif
