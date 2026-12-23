/******************************************************************************
 * Qwt Widget Library
 * Copyright (C) 1997   Josef Wilgen
 * Copyright (C) 2002   Uwe Rathmann
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the Qwt License, Version 1.0
 *****************************************************************************/

#include "qwt_plot_dict.h"
#include <algorithm>

class QwtPlotDict::PrivateData
{
  public:

    class ItemList : public QList< QwtPlotItem* >
    {
      public:
        void insertItem( QwtPlotItem* item )
        {
            if ( item == nullptr )
                return;

            QList< QwtPlotItem* >::iterator it =
                std::upper_bound( begin(), end(), item, LessZThan() );
            insert( it, item );
        }

        void removeItem( QwtPlotItem* item )
        {
            if ( item == nullptr )
                return;

            QList< QwtPlotItem* >::iterator it =
                std::lower_bound( begin(), end(), item, LessZThan() );

            for ( ; it != end(); ++it )
            {
                if ( item == *it )
                {
                    erase( it );
                    break;
                }
            }
        }
      private:
        class LessZThan
        {
          public:
            inline bool operator()( const QwtPlotItem* item1,
                const QwtPlotItem* item2 ) const
            {
                return item1->z() < item2->z();
            }
        };
    };

    ItemList itemList;
    bool autoDelete = true;
};

/*!
   Constructor

   Auto deletion is enabled.
   \sa setAutoDelete(), QwtPlotItem::attach()
 */
QwtPlotDict::QwtPlotDict()
    : m_data( new PrivateData )
{
}

/*!
   Destructor

   If autoDelete() is on, all attached items will be deleted
   \sa setAutoDelete(), autoDelete(), QwtPlotItem::attach()
 */
QwtPlotDict::~QwtPlotDict()
{
    detachItems( m_data->autoDelete );
}

/*!
   En/Disable Auto deletion

   If Auto deletion is on all attached plot items will be deleted
   in the destructor of QwtPlotDict. The default value is on.

   \sa autoDelete(), insertItem()
 */
void QwtPlotDict::setAutoDelete( bool autoDelete )
{
    m_data->autoDelete = autoDelete;
}

/*!
   \return true if auto deletion is enabled
   \sa setAutoDelete(), insertItem()
 */
bool QwtPlotDict::autoDelete() const
{
    return m_data->autoDelete;
}

/*!
   Insert a plot item

   \param item PlotItem
   \sa removeItem()
 */
void QwtPlotDict::insertItem( QwtPlotItem* item )
{
    m_data->itemList.insertItem( item );
}

/*!
   Remove a plot item

   \param item PlotItem
   \sa insertItem()
 */
void QwtPlotDict::removeItem( QwtPlotItem* item )
{
    m_data->itemList.removeItem( item );
}

/*!
   Detach items from the dictionary

   \param metaObject If nullptr detach all items, otherwise only items
                     inheriting metaObject.
   \param autoDelete If true, delete all detached items
 */
void QwtPlotDict::detachItems( const QMetaObject* metaObject, bool autoDelete )
{
    const auto list = m_data->itemList;

    for ( auto* item : list )
    {
        if ( metaObject == nullptr || metaObject->cast( item ) )
        {
            item->attach( nullptr );

            if ( autoDelete )
                delete item;
        }
    }
}

/*!
   \brief A QwtPlotItemList of all attached plot items.

   Use caution when iterating these lists, as removing/detaching an item will
   invalidate the iterator. Instead you can place pointers to objects to be
   removed in a removal list, and traverse that list later.

   \return List of all attached plot items.
 */
const QwtPlotItemList& QwtPlotDict::itemList() const
{
    return m_data->itemList;
}

/*!
   \return List of all attached plot items being derived from a specific class

   f.e itemList( &QwtPlotCurve::staticMetaObject ) returns a list with
   all items being derived from QwtPlotCurve.

   \param metaObject Meta object of an instance derived from QwtPlotItem
          or a static metaObject
 */

QwtPlotItemList QwtPlotDict::itemList( const QMetaObject* metaObject ) const
{
    if ( metaObject == nullptr )
        return m_data->itemList;

    QwtPlotItemList list;

    for ( auto* item : m_data->itemList )
    {
        if ( metaObject->cast( item ) )
            list += item;
    }

    return list;
}
