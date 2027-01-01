/******************************************************************************
 * Qwt Widget Library
 * Copyright (C) 1997   Josef Wilgen
 * Copyright (C) 2002   Uwe Rathmann
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the Qwt License, Version 1.0
 *****************************************************************************/

#ifndef QWT_UTILS_H
#define QWT_UTILS_H

#include "qwt_global.h"

class QSize;
class QPoint;
class QFont;
class QWheelEvent;

QSize qwtExpandedToGlobalStrut( const QSize& );

QPoint qwtWheelPosition( const QWheelEvent* );
int qwtWheelDelta( const QWheelEvent* );

QFont qwtResolvedFont( const QFont& );

#endif
