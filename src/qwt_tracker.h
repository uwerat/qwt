/******************************************************************************
 * Qwt Widget Library
 * Copyright (C) 1997   Josef Wilgen
 * Copyright (C) 2002   Uwe Rathmann
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the Qwt License, Version 1.0
 *****************************************************************************/

#ifndef QWT_TRACKER
#define QWT_TRACKER

#include "qwt_global.h"

#include <qobject.h>
#include <qnamespace.h>

class QWidget;
class QPainter;
class QPen;
class QRect;

class QWT_EXPORT QwtTracker : public QObject
{
    Q_OBJECT

    Q_PROPERTY( bool isEnabled READ isEnabled WRITE setEnabled )

    Q_PROPERTY( Qt::MouseButtons activationButtons
        READ activationButtons WRITE setActivationButtons )

    Q_PROPERTY( Qt::Orientations crossHair READ crossHair WRITE setCrossHair )
    Q_PROPERTY( QPen crossHairPen READ crossHairPen WRITE setCrossHairPen )

  public:
    explicit QwtTracker( QWidget* parent );
    virtual ~QwtTracker();

    void setCrossHair( Qt::Orientations );
    Qt::Orientations crossHair() const;

    // Qt::NoButton: active regardless of mouse button states
    void setActivationButtons( Qt::MouseButtons );
    Qt::MouseButtons activationButtons() const;

    void setCrossHairPen( const QPen& );
    QPen crossHairPen() const;

    bool isEnabled() const;
    bool isActive() const;

    QPoint position() const;

    QWidget* parentWidget();
    const QWidget* parentWidget() const;

    void setBorderRadius( double );
    double borderRadius() const;

    void setBorderPen( const QPen& );
    QPen borderPen() const;

    void setBackgroundBrush( const QBrush& );
    QBrush backgroundBrush() const;

    void setInfoWidget( QWidget* );

    QWidget* infoWidget();
    const QWidget* infoWidget() const;

    virtual bool event( QEvent* ) QWT_OVERRIDE;
    virtual bool eventFilter( QObject*, QEvent* ) QWT_OVERRIDE;

  public Q_SLOTS:
    void setEnabled( bool );

  Q_SIGNALS:
    /*!
       A signal indicating, when the picker has been activated.
       Together with setEnabled() it can be used to implement
       selections with more than one picker.

       \param on True, when the picker has been activated
     */
    void activated( bool on );
    void tracked( const QPoint& );

  protected:
    virtual void updateDisplay();

  private:
    void setActive( bool );
    void setMouseTracking( bool );
    void reset();

    class PrivateData;
    PrivateData* m_data;
};

#endif
