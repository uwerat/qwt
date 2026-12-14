/******************************************************************************
 * Qwt Widget Library
 * Copyright (C) 1997   Josef Wilgen
 * Copyright (C) 2002   Uwe Rathmann
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the Qwt License, Version 1.0
 *****************************************************************************/

#ifndef QWT_QT_COMPAT_H
#define QWT_QT_COMPAT_H

#include "qwt_global.h"

#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    using qwtsizetype = qsizetype;
#else
    #include <cstddef>
    using qwtsizetype = std::ptrdiff_t;
#endif

#endif
