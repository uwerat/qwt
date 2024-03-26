/******************************************************************************
 * Qwt Widget Library
 * Copyright (C) 1997   Josef Wilgen
 * Copyright (C) 2002   Uwe Rathmann
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the Qwt License, Version 1.0
 *****************************************************************************/

#ifndef QWT_PLOT_TRACKER_BOX_H
#define QWT_PLOT_TRACKER_BOX_H

#include "qwt_global.h"
#include <qwidget.h>

class QwtPlotTracker;

class QwtPlotTrackerBox : public QWidget
{
    Q_OBJECT

  public:
    QwtPlotTrackerBox( QwtPlotTracker*, QWidget* parent = NULL );
    virtual ~QwtPlotTrackerBox();

    void setMaxColumns( uint numColums );
    uint maxColumns() const;

  public Q_SLOTS:
    void updateBox();

  private:
    void updateTitle();

    void updateItems();
    void shrinkItems( int size );

    class PrivateData;
    PrivateData* m_data;
};

#endif
