/*****************************************************************************
 * Qwt Examples - Copyright (C) 2002 Uwe Rathmann
 * This file may be used under the terms of the 3-clause BSD License
 *****************************************************************************/

#pragma once

#include <QwtPlot>

class QwtPlotMultiBarChart;

class BarChart : public QwtPlot
{
    Q_OBJECT

  public:
    BarChart( QWidget* = NULL );

  public Q_SLOTS:
    void setMode( int );
    void setOrientation( int );
    void exportChart();
    void showAllBars();

  private Q_SLOTS:
    void legendChecked( const QVariant& itemInfo, bool on, int index );

  private:
    void populate();
    void syncLegendCheckedState();

    QwtPlotMultiBarChart* m_barChartItem;
};
