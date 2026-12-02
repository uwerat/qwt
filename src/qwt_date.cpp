/******************************************************************************
 * Qwt Widget Library
 * Copyright (C) 1997   Josef Wilgen
 * Copyright (C) 2002   Uwe Rathmann
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the Qwt License, Version 1.0
 *****************************************************************************/

#include "qwt_date.h"
#include "qwt_math.h"

#include <qdebug.h>
#include <qlocale.h>
#include <qtimezone.h>

#include <limits>

static inline Qt::DayOfWeek qwtFirstDayOfWeek(
    QwtDate::WeekAlignment weekAlignment )
{
    return ( weekAlignment == QwtDate::ISO8601 )
        ? Qt::Monday : QLocale().firstDayOfWeek();
}

static QDate qwtCeilDateToWeek(
    const QDate& date, QwtDate::WeekAlignment weekAlignment )
{
    const auto firstDay = qwtFirstDayOfWeek( weekAlignment );

    int offset = date.dayOfWeek() - firstDay;
    if ( offset < 0 )
        offset += 7;

    return date.addDays( -offset );
}

static QString qwtExpandedFormat( const QString& format,
    const QDateTime& dateTime, QwtDate::WeekAlignment weekAlignment )
{
    const int week = QwtDate::weekNumber( dateTime.date(), weekAlignment );

    QString weekNo;
    weekNo.setNum( week );

    QString weekNoWW;
    if ( weekNo.length() == 1 )
        weekNoWW += QLatin1Char( '0' );

    weekNoWW += weekNo;

    QString fmt = format;
    fmt.replace( QLatin1String( "ww" ), weekNoWW );
    fmt.replace( QLatin1Char( 'w' ), weekNo );

    if ( week == 1 && dateTime.date().month() != 1 )
    {
        // in case of week 1, we might need to increment the year

        QLatin1String s_yyyy( "yyyy" );
        QLatin1String s_yy( "yy" );

        // week 1 might start in the previous year

        bool doReplaceYear = fmt.contains( s_yy );

        if ( doReplaceYear )
        {
            if ( fmt.contains( 'M' ) )
            {
                // in case of also having 'M' we have a conflict about
                // which year to show

                doReplaceYear = false;
            }
            else
            {
                // in case of also having 'd' or 'dd' we have a conflict about
                // which year to show

                int numD = 0;

                for ( int i = 0; i < fmt.size(); i++ )
                {
                    if ( fmt[i] == 'd' )
                    {
                        numD++;
                    }
                    else
                    {
                        if ( numD > 0 && numD <= 2 )
                            break;

                        numD = 0;
                    }
                }

                if ( numD > 0 && numD <= 2 )
                    doReplaceYear = false;
            }
        }

        if ( doReplaceYear )
        {
            const QDate dt( dateTime.date().year() + 1, 1, 1 );
            const QString dtString = QLocale().toString( dt, s_yyyy );

            if ( fmt.contains( s_yyyy ) )
            {
                fmt.replace( s_yyyy, dtString );
            }
            else
            {
                fmt.replace( s_yy, dtString );
            }
        }
    }

    return fmt;
}

static QDateTime qwtFloorDateTime( const QDateTime& dateTime,
    int intervalType, QwtDate::WeekAlignment weekAlignment = QwtDate::ISO8601 )
{
    auto dt = dateTime;

    if ( intervalType < QwtDate::Day )
    {
        /*
            dateTime might be close to where DST turns on/off. Usually
            time transitions always happen on a full hour but it is not
            safe to rely on it. So we better substract instead of setting to 0. 
         */

        switch ( intervalType )
        {
            case QwtDate::Second:
            {
                dt = dt.addMSecs( -dt.time().msec() );
                break;
            }
            case QwtDate::Minute:
            {
                dt = dt.addMSecs( -dt.time().msec() );
                dt = dt.addSecs( -dt.time().second() );
                break;
            }
            case QwtDate::Hour:
            {
                dt = dt.addMSecs( -dt.time().msec() );
                dt = dt.addSecs( -( 60 * dt.time().minute() + dt.time().second() ) );
                break;
            }
        }
    }
    else
    {
        dt.setTime( QTime( 0, 0 ) );

        const auto date = dt.date();

        switch ( intervalType )
        {
            case QwtDate::Week:
            {
                dt.setDate( qwtCeilDateToWeek( date, weekAlignment ) );
                break;
            }
            case QwtDate::Month:
            {
                dt.setDate( QDate( date.year(), date.month(), 1 ) );
                break;
            }
            case QwtDate::Year:
            {
                dt.setDate( QDate( date.year(), 1, 1 ) );
                break;
            }
        }
    }

    return dt;
}

/*!
   Translate from double to QDateTime

   \param value Number of milliseconds since the epoch,
               1970-01-01T00:00:00 UTC
   \param timeSpec Time specification
   \return Datetime value

   \sa toDouble(), QDateTime::setMSecsSinceEpoch()
 */
QDateTime QwtDate::toDateTime( double value, const QTimeZone& timeZone )
{
    return QDateTime::fromMSecsSinceEpoch( qRound64( value ), timeZone );
}

/*!
   Translate from QDateTime to double

   \param dateTime Datetime value
   \return Number of milliseconds since 1970-01-01T00:00:00 UTC has passed.

   \sa toDateTime(), QDateTime::toMSecsSinceEpoch()
   \warning QDateTime uses 64 bits, while a double has only 53 significant.
            This leads to rounding errors for values outside
            [-283458-03-21 15:00:59.008, 287396-10-12 08:59:00.992 UTC]
 */
double QwtDate::toDouble( const QDateTime& dateTime )
{
    return static_cast< double >( dateTime.toMSecsSinceEpoch() );
}

/*!
   Ceil a datetime according the interval type

   \param dateTime Datetime value
   \param intervalType Interval type, how to ceil.
                      F.e. when intervalType = QwtDate::Months, the result
                      will be ceiled to the next beginning of a month
   \param weekAlignment How to align weeks
   \return Ceiled datetime
   \sa floor()
 */
QDateTime QwtDate::ceil( const QDateTime& dateTime,
    IntervalType intervalType, WeekAlignment weekAlignment )
{
    if ( !dateTime.isValid() )
        return dateTime;

    auto dt = dateTime;

    switch ( intervalType )
    {
        case QwtDate::Millisecond:
        {
            break;
        }
        case QwtDate::Second:
        {
            dt = qwtFloorDateTime( dt, intervalType );
            if ( dt < dateTime )
                dt = dt.addSecs( 1 );

            break;
        }
        case QwtDate::Minute:
        {
            dt = qwtFloorDateTime( dt, intervalType );
            if ( dt < dateTime )
                dt = dt.addSecs( 60 );

            break;
        }
        case QwtDate::Hour:
        {
            dt = qwtFloorDateTime( dt, intervalType );
            if ( dt < dateTime )
                dt = dt.addSecs( 3600 );

            break;
        }
        case QwtDate::Day:
        {
            dt = qwtFloorDateTime( dt, intervalType );
            if ( dt < dateTime )
                dt = dt.addDays( 1 );

            break;
        }
        case QwtDate::Week:
        {
            dt = qwtFloorDateTime( dt, intervalType, weekAlignment );
            if ( dt < dateTime )
                dt = dt.addDays( 7 );

            break;
        }
        case QwtDate::Month:
        {
            dt = qwtFloorDateTime( dt, intervalType );
            if ( dt < dateTime )
                dt = dt.addMonths( 1 );

            break;
        }
        case QwtDate::Year:
        {
            dt.setTime( QTime( 0, 0 ) );

            const QDate d = dateTime.date();

            int year = d.year();
            if ( d.month() > 1 || d.day() > 1 || !dateTime.time().isNull() )
                year++;

            if ( year == 0 )
                year++; // there is no year 0

            dt.setDate( QDate( year, 1, 1 ) );
            break;
        }
    }

    return dt;
}

/*!
   Floor a datetime according the interval type

   \param dateTime Datetime value
   \param intervalType Interval type, how to ceil.
                      F.e. when intervalType = QwtDate::Months,
                      the result will be ceiled to the next
                      beginning of a month
   \param weekAlignment How to align weeks
   \return Floored datetime
   \sa floor()
 */
QDateTime QwtDate::floor( const QDateTime& dateTime,
    IntervalType intervalType, WeekAlignment weekAlignment )
{
    if ( !dateTime.isValid() )
        return dateTime;

    return qwtFloorDateTime( dateTime, intervalType, weekAlignment );
}

/*!
   \brief Date of the first day of the first week for a year

   \param year Year
   \param weekAlignment How to align weeks
   \return First day of the first week

   \sa QLocale::firstDayOfWeek(), weekNumber()
 */
QDate QwtDate::dateOfFirstWeek( int year, WeekAlignment weekAlignment )
{
    QDate jan1( year, 1, 1 );

    QDate date = qwtCeilDateToWeek( jan1, weekAlignment );

    const auto minDays = ( weekAlignment == QwtDate::ISO8601 ) ? 4 : 1;
    if ( date.daysTo( jan1 ) + 1 < minDays )
        date = date.addDays( 7 );

    return date;
}

/*!
   Find the week number of a date

   \param date Date
   \param weekAlignment How to align weeks

   \return Week number, starting with 1
 */
int QwtDate::weekNumber( const QDate& date, WeekAlignment weekAlignment )
{
    if ( !date.isValid() )
        return 0;

    int weekNo;

    if ( weekAlignment == QwtDate::ISO8601 )
    {
        weekNo = date.weekNumber();
    }
    else
    {
        const QDate weekStart = qwtCeilDateToWeek( date, weekAlignment );

        const auto year = date.year();

        QDate dt0 = dateOfFirstWeek( year, weekAlignment );
        if ( weekStart < dt0 )
        {
            dt0 = dateOfFirstWeek( year - 1, weekAlignment );
        }
        else
        {
            if ( date.daysTo( QDate( year, 12, 31 ) ) < 7 )
            {
                QDate nextDateOfWeek0 = dateOfFirstWeek( year + 1, weekAlignment );
                if ( weekStart >= nextDateOfWeek0 )
                    dt0 = nextDateOfWeek0;
            }
        }

        weekNo = dt0.daysTo(weekStart) / 7 + 1;
    }

    return weekNo;
}

/*!
   Translate a datetime into a string

   Beside the format expressions documented in QDateTime::toString()
   the following expressions are supported:

   - w\n
    week number: ( 1 - 53 )
   - ww\n
    week number with a leading zero ( 01 - 53 )

   As week 1 usually starts in the previous year a special rule
   is applied for formats, where the year is expected to match the
   week number - even if the date belongs to the previous year.

   \param dateTime Datetime value
   \param format Format string
   \param weekAlignment How to align weeks

   \return Datetime string
   \sa QDateTime::toString(), weekNumber(), QwtDateScaleDraw
 */
QString QwtDate::toString( const QDateTime& dateTime,
    const QString& format, WeekAlignment weekAlignment )
{
    QString fmt = format;
    if ( fmt.contains( 'w' ) )
    {
        fmt = qwtExpandedFormat( fmt, dateTime, weekAlignment );
    }

    return QLocale().toString( dateTime, fmt );
}
