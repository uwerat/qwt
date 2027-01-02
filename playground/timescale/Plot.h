/*****************************************************************************
 * Qwt Examples - Copyright (C) 2002 Uwe Rathmann
 * This file may be used under the terms of the 3-clause BSD License
 *****************************************************************************/

#pragma once

#include <QwtPlot>

class Settings;
QT_FORWARD_DECLARE_CLASS( QTimeZone );

class Plot : public QwtPlot
{
    Q_OBJECT

  public:
    Plot( QWidget* parent = nullptr );

  public Q_SLOTS:
    void applySettings( const Settings& );

  private:
    void initAxis( int axis, const QString& title, const QTimeZone& );
    void applyAxisSettings( int axis, const Settings& );
};
