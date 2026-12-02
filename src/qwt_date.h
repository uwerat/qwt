/******************************************************************************
 * Qwt Widget Library
 * Copyright (C) 1997   Josef Wilgen
 * Copyright (C) 2002   Uwe Rathmann
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the Qwt License, Version 1.0
 *****************************************************************************/

#ifndef QWT_DATE_H
#define QWT_DATE_H

#include "qwt_global.h"
#include <qdatetime.h>

/*!
   \brief A collection of methods around date/time values

   QwtDate offers methods to translate from QDateTime to double and v.v.

   A double is interpreted as the number of milliseconds since
   1970-01-01T00:00:00 Universal Coordinated Time - also known
   as "The Epoch". This corresponds with the internal representation
   of a QDateTime.

   An axis for a date/time interval is expected to be aligned
   and divided in time/date units like seconds, minutes, ...
   QwtDate offers several algorithms that are needed to
   calculate these axes.

   \sa QwtDateScaleEngine, QwtDateScaleDraw, QDate, QTime, QDateTime

   \note The significance of a double ( 53 bits ) is below a
         QInt64 ( used by QDateTime ). So the translation from QDateTime
         to double will have rounding errors for dates very far from Epoch.
         The interval for the years that can be stored in 64 bits is about
         [ -292275056, +292278994 ], while for 53 bits it is
         only [-283458, 287396].
*/
namespace QwtDate
{
    /*!
       WeekAlignment specifies how to find:

          - first day of a week
          - first week of a year 
     */
    enum WeekAlignment
    {
        /*!
           The week always starts at Monday.

           Week 1 is starting with the Monday in the period 29 December to 4 January
           ( = the first week with at least four days in the new year )

           This corresponds to the numbering that is implemented in QDate::weekNumber().

           \note QLocale::firstDayOfWeek() has no effect
         */
        ISO8601,

        /*!
           The week starts at QLocale::firstDayOfWeek()

           Week 1 starts on the first occurrence of the first day of the week
           F.e in the U.S the first week starts with the first Sunday in a year.

           \note In the U.S. this definition is more common than ISO 8601
         */
        LocaleAware
    };

    /*!
       Classification of an time interval

       Time intervals needs to be classified to decide how to
       align and divide it.
     */
    enum IntervalType
    {
        //! The interval is related to milliseconds
        Millisecond,

        //! The interval is related to seconds
        Second,

        //! The interval is related to minutes
        Minute,

        //! The interval is related to hours
        Hour,

        //! The interval is related to days
        Day,

        //! The interval is related to weeks
        Week,

        //! The interval is related to months
        Month,

        //! The interval is related to years
        Year
    };

    QWT_EXPORT QDateTime toDateTime( double value, const QTimeZone& );
    QWT_EXPORT double toDouble( const QDateTime& );

    QWT_EXPORT QDateTime ceil(
        const QDateTime&, IntervalType, WeekAlignment = ISO8601 );

    QWT_EXPORT QDateTime floor(
        const QDateTime&, IntervalType, WeekAlignment = ISO8601 );

    QWT_EXPORT QDate dateOfFirstWeek( int year, WeekAlignment );
    QWT_EXPORT int weekNumber( const QDate&, WeekAlignment );

    QWT_EXPORT QString toString( const QDateTime&,
        const QString& format, WeekAlignment );
};

#endif
