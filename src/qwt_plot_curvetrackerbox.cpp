/******************************************************************************
 * Qwt Widget Library
 * Copyright (C) 1997   Josef Wilgen
 * Copyright (C) 2002   Uwe Rathmann
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the Qwt License, Version 1.0
 *****************************************************************************/

#include "qwt_plot_curvetrackerbox.h"
#include "qwt_plot.h"
#include "qwt_plot_curve.h"
#include "qwt_text.h"

class QwtPlotCurveTrackerBox::PrivateData
{
  public:
    PrivateData()
        : interpolationMode( ClosestPoint )
    {
    }

    InterpolationMode interpolationMode;
};

QwtPlotCurveTrackerBox::QwtPlotCurveTrackerBox( QWidget* parent )
    : QwtPlotTrackerBox( parent )
    , m_data( new PrivateData() )
{
    m_data = new PrivateData;
}

QwtPlotCurveTrackerBox::~QwtPlotCurveTrackerBox()
{
    delete m_data;
}

void QwtPlotCurveTrackerBox::setInterpolationMode( InterpolationMode mode )
{
    m_data->interpolationMode = mode;
}

QwtPlotCurveTrackerBox::InterpolationMode QwtPlotCurveTrackerBox::interpolationMode() const
{
    return m_data->interpolationMode;
}

QwtText QwtPlotCurveTrackerBox::infoAt(
    const QwtPlotItem* plotItem, const QPointF& pos ) const
{
    if ( plotItem == nullptr || plotItem->rtti() != QwtPlotItem::Rtti_PlotCurve )
        return QwtText();

    auto curve = static_cast< const QwtPlotCurve* >( plotItem );

    const QRectF br = curve->boundingRect();
    if ( br.width() <= 0.0 )
        return QwtText();

    const QwtAxisId xAxis = curve->xAxis();
    const QwtAxisId yAxis = curve->yAxis();

    QString valueString;

    switch( m_data->interpolationMode )
    {
        case InterpolatedX:
        {
            const double x = curve->interpolatedValueAt( Qt::Vertical, pos.y() );
            if ( qIsNaN( x ) )
                return QwtText();

            valueString = valueText( xAxis, x );
            break;
        }

        case InterpolatedY:
        {
            const double y = curve->interpolatedValueAt( Qt::Horizontal, pos.x() );
            if ( qIsNaN( y ) )
                return QwtText();

            valueString = valueText( yAxis, y );
            break;
        }

        case Interpolated:
        {
            // TODO ...
            break;
        }

        case ClosestPoint:
        default:
        {
            const auto plot = this->plot();

            // searching in paint device coordinates
            const double x = plot->transform( xAxis, pos.x() );
            const double y = plot->transform( yAxis, pos.y() );

            double dist;
            const int index = curve->closestPoint( QPointF( x, y ), &dist );

            const double maxDist = 25.0; // should be adjustable for the user

            if ( index < 0 || dist >= maxDist )
                return QwtText();

            const QPointF sample = curve->sample( index );

            valueString = valueText( xAxis, sample.x() )
                + ", " + valueText( yAxis, sample.y() );
        }
    }

    QwtText info( valueString + ": " + curve->title().text() );
    info.setRenderFlags( Qt::AlignLeft | Qt::AlignVCenter );

    return info;
}

QString QwtPlotCurveTrackerBox::valueText( QwtAxisId axisId, double value ) const
{
    Q_UNUSED( axisId );

    const int precision = 2;
    const int fieldWidth = 1 + 2 + 1 + precision;

    return QString( "%1" ).arg( value, fieldWidth, 'f', precision );
}

static inline QString qwtTitleInfo( const QwtPlotCurveTrackerBox* box,
    QwtAxisId axisId, const QPoint& pos )
{
    const auto plot = box->plot();

    QString info = plot->axisTitle( axisId ).text();
    if ( info.isEmpty() )
        info = QwtAxis::isXAxis( axisId ) ? "X" : "Y";

    info += ": ";

    double value = QwtAxis::isXAxis( axisId ) ? pos.x() : pos.y();
    value = plot->invTransform( axisId, value );

    info += box->valueText( axisId, value );

    return info;
}

QwtText QwtPlotCurveTrackerBox::titleAt( const QPoint& pos ) const
{
    QString info;

    // what about YRight/XTop TODO ...

    const QWidget* canvas = plot()->canvas();

    switch( m_data->interpolationMode )
    {
        case InterpolatedX:
        {
            if ( pos.y() < 0 || pos.y() > canvas->height() )
                return QwtText();

            info = qwtTitleInfo( this, QwtAxis::YLeft, pos );
            break;
        }
        case InterpolatedY:
        {
            if ( pos.x() < 0 || pos.x() > canvas->width() )
                return QwtText();

            info = qwtTitleInfo( this, QwtAxis::XBottom, pos );
            break;
        }
        case Interpolated:
        case ClosestPoint:
        default:
        {
            if ( !canvas->contentsRect().contains( pos ) )
                return QwtText();

            const QString infoX = qwtTitleInfo( this, QwtAxis::XBottom, pos );
            const QString infoY = qwtTitleInfo( this, QwtAxis::YLeft, pos );

            info = infoX;
            if ( !( infoX.isEmpty() || infoY.isEmpty() ) )
                info += ", ";

            info += infoY;
        }
    }

    QwtText text( info );
    text.setRenderFlags( Qt::AlignRight | Qt::AlignVCenter );

    return text;
}

#if QWT_MOC_INCLUDE
#include "moc_qwt_plot_curvetrackerbox.cpp"
#endif
