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

#include <qrect.h>
#include <qvector.h>

class QSize;
class QPoint;
class QFont;
class QWheelEvent;
class QWidget;
class QPainter;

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
