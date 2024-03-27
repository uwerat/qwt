/*****************************************************************************
* Qwt Examples - Copyright (C) 2002 Uwe Rathmann
* This file may be used under the terms of the 3-clause BSD License
*****************************************************************************/

#include "Plot.h"

#include <QwtPickerMachine>
#include <QwtPlotCanvas>
#include <QwtPlotTextLabel>
#include <QwtPlotCurve>
#include <QwtPlotLayout>
#include <QwtScaleWidget>
#include <QwtSymbol>
#include <QwtSyntheticPointData>
#include <QwtMath>
#include <qwt_plot_tracker.h>
#include <qwt_plot_curvetrackerbox.h>

#include <QtMath>

static const char* colors[] =
{
    "DarkRed", "DarkSeaGreen", "LightSalmon", "DarkBlue", "Lime",
    "DodgerBlue", "Limegreen", "DarkCyan", "Goldenrod", "Aquamarine", "DarkOrchid",
    "ForestGreen", "DarkMagenta", "Fuchsia", "LightCoral", "DarkTurquoise", "Gainsboro",
    "Azure", "Bisque", "DarkOrange", "BlanchedAlmond", "Blue", "BlueViolet", "Brown",
    "Burlywood", "DarkOliveGreen", "CadetBlue", "Chartreuse", "Aqua", "DarkKhaki",
    "Chocolate", "Coral", "CornflowerBlue", "Cornsilk", "Crimson", "Cyan", "DarkGreen",
    "DeepPink", "DeepSkyBlue", "DodgerBlue", "FireBrick", "LightGray", "FloralWhite",
    "GhostWhite", "LightSeaGreen", "LightSlateGray", "Gold", "DarkSalmon", "AntiqueWhite",
    "LightPink", "Green", "LightBlue", "LightCyan", "GreenYellow", "Grey", "Honeydew",
    "DarkGoldenrod", "LightSkyBlue", "HotPink", "Lavender", "IndianRed", "Indigo",
    "Ivory", "Khaki", "LavenderBlush", "LawnGreen", "LemonChiffon", "LightGreen",
    "LightGrey", "LightYellow", "Beige", "Linen"
};

namespace
{
    inline QColor gray( int value, int alpha )
    {
        return QColor( value, value, value, alpha );
    }

    class CurveData : public QwtSyntheticPointData
    {
      public:
        CurveData( double offset, double amplitude )
            : QwtSyntheticPointData( 50, QwtInterval( 0.0, 10.0 ) )
            , m_offset( offset )
            , m_amplitude( amplitude )
        {
        }

        virtual double y( double x ) const QWT_OVERRIDE
        {
            return qFastSin( x + m_offset ) * m_amplitude;
        }

      private:
        const double m_offset;
        const double m_amplitude;
    };

    class Curve : public QwtPlotCurve
    {
      public:
        Curve( const QString& colorName, double offset, double amplitude )
        {
            setTitle( colorName );

            // for the tracker
            setLegendAttributes( QwtPlotCurve::LegendShowSymbol );

            const QColor color( colorName );

            setPen( color, 1 );
            setRenderHint( QwtPlotItem::RenderAntialiased, true );

            QwtSymbol* symbol = new QwtSymbol( QwtSymbol::Ellipse,
                QBrush( color ), Qt::NoPen, QSize( 2, 2 ) );
            setSymbol( symbol );

            setData( new CurveData( offset, amplitude ) );
        }
    };

    class TitleLabel : public QwtPlotTextLabel
    {
      public:
        TitleLabel( const char* title )
        {
            QwtText text( title );
            text.setColor( Qt::white );
            text.setRenderFlags( Qt::AlignHCenter | Qt::AlignTop );

            QFont font;
            font.setBold( true );
            text.setFont( font );

            setText( text );
        };
    };

    class TrackerBox : public QwtPlotCurveTrackerBox
    {
      public:
        TrackerBox()
        {
            setInterpolationMode( InterpolatedY );
        }

      protected:
        QwtText titleAt( const QPoint& pos ) const QWT_OVERRIDE
        {
            QwtText title = QwtPlotCurveTrackerBox::titleAt( pos );
            title.setFont( QFont( "monospace", 10 ) );
            title.setColor( gray( 255, 255 ) );

            return title;
        }

        QwtText infoAt( const QwtPlotItem* plotItem,
            const QPointF& pos ) const QWT_OVERRIDE
        {
            QwtText text = QwtPlotCurveTrackerBox::infoAt( plotItem, pos );

            // a monospace font to have the numbers aligned
            text.setFont( QFont( "monospace", 8 ) );
            text.setColor( gray( 255, 255 ) );

            return text;
        }
    };

    class Tracker : public QwtPlotTracker
    {
      public:
        Tracker( QWidget* canvas )
            : QwtPlotTracker( canvas )
        {
            const QPen pen( "MediumOrchid" );

            setCrossHair( Qt::Vertical );
            setCrossHairPen( QPen( "MediumOrchid" ) );

            setBorderPen( QPen( gray( 220, 180 ), 2 ) );
            setBorderRadius( 10 );

            setBackgroundBrush( gray( 20, 180 ) );

#if 0
            setActivationButtons( Qt::LeftButton );
#endif
            setInfoWidget( new TrackerBox() );
        }

    };
}

Plot::Plot( QWidget* parent )
    : QwtPlot( parent)
{
    setPalette( Qt::black );

    // we want to have the axis scales like a frame around the canvas
    plotLayout()->setAlignCanvasToScales( true );
    for ( int axisPos = 0; axisPos < QwtAxis::AxisPositions; axisPos++ )
        axisWidget( axisPos )->setMargin( 0 );

    setAxisAutoScale( QwtPlot::yLeft, true );
    setAxisAutoScale( QwtPlot::xBottom, true );

    QwtPlotCanvas* canvas = new QwtPlotCanvas();
    canvas->setAutoFillBackground( false );
    canvas->setFrameStyle( QFrame::NoFrame );
    setCanvas( canvas );

    // a title
    TitleLabel* titleLabel = new TitleLabel( "Tracker Demo" );
    titleLabel->attach( this );

    // curves

    for ( int i = 0; i < 8; i++ )
    {
        const int index = static_cast< int >
            ( i % ( sizeof( colors ) / sizeof( colors[0] ) ) );

        Curve* curve = new Curve( colors[index],
            ( qwtRand() % 100 ) / 20.0, qwtRand() % 100 );
        curve->attach( this );
    }

    // tracker
    (void) new Tracker( this->canvas() );
}
