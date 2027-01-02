/******************************************************************************
 * Qwt Widget Library
 * Copyright (C) 1997   Josef Wilgen
 * Copyright (C) 2002   Uwe Rathmann
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the Qwt License, Version 1.0
 *****************************************************************************/

#ifndef QWT_GLOBAL_H
#define QWT_GLOBAL_H

#include <qglobal.h>
#include "qwt_export.h"

#if QT_VERSION < QT_VERSION_CHECK( 5, 6, 0 )
    static_assert( false, "Qwt requires Qt >= 5.6" );
#endif

// QWT_VERSION is (major << 16) + (minor << 8) + patch.

#define QWT_VERSION       0x060400
#define QWT_VERSION_STR   "6.4.0"

/*
   QTypeInfo is part of QT_NAMESPACE, while the Qwt types currently live in
   the global namespace. Place their specializations in QT_NAMESPACE.
 */
#define QWT_DECLARE_TYPEINFO( TYPE, FLAGS ) \
    QT_BEGIN_NAMESPACE \
    Q_DECLARE_TYPEINFO( TYPE, FLAGS ); \
    QT_END_NAMESPACE

#if defined( _MSC_VER ) /* MSVC Compiler */
/* inherits via dominance */
#pragma warning(disable: 4250)
#endif // _MSC_VER

#endif
