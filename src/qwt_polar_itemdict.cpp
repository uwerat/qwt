/******************************************************************************
 * QwtPolar Widget Library
 * Copyright (C) 2008   Uwe Rathmann
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the Qwt License, Version 1.0
 *****************************************************************************/

#include "qwt_polar_itemdict.h"

class QwtPolarItemDict::PrivateData
{
  public:
    class ItemList : public QList< QwtPolarItem* >
    {
        using Inherited = QList< QwtPolarItem* >;

      public:
        void insertItem( QwtPolarItem* item )
        {
            if ( item == nullptr )
                return;

            // Unfortunately there is no inSort operation
            // for lists in Qt4. The implementation below
            // is slow, but there shouldn't be many plot items.

            for ( auto it = begin(); it != end(); ++it )
            {
                if ( *it == item )
                    return;

                if ( ( *it )->z() > item->z() )
                {
                    insert( it, item );
                    return;
                }
            }
            append( item );
        }

        void removeItem( QwtPolarItem* item )
        {
            if ( item == nullptr )
                return;

            for ( auto it = begin(); it != end(); ++it )
            {
                if ( item == *it )
                {
                    erase( it );
                    return;
                }
            }
        }
    };

    ItemList itemList;
    bool autoDelete;
};

/*!
   Constructor

   Auto deletion is enabled.
   \sa setAutoDelete, attachItem
 */
QwtPolarItemDict::QwtPolarItemDict()
    : m_data( new PrivateData )
{
    m_data->autoDelete = true;
}

/*!
   Destructor

   If autoDelete is on, all attached items will be deleted
   \sa setAutoDelete, autoDelete, attachItem
 */
QwtPolarItemDict::~QwtPolarItemDict()
{
    detachItems( m_data->autoDelete );
}

/*!
   En/Disable Auto deletion

   If Auto deletion is on all attached plot items will be deleted
   in the destructor of QwtPolarItemDict. The default value is on.

   \sa autoDelete, attachItem
 */
void QwtPolarItemDict::setAutoDelete( bool autoDelete )
{
    m_data->autoDelete = autoDelete;
}

/*!
   \return true if auto deletion is enabled
   \sa setAutoDelete, attachItem
 */
bool QwtPolarItemDict::autoDelete() const
{
    return m_data->autoDelete;
}

/*!
   Insert a plot item

   \param item PlotItem
   \sa removeItem()
 */
void QwtPolarItemDict::insertItem( QwtPolarItem* item )
{
    m_data->itemList.insertItem( item );
}

/*!
   Remove a plot item

   \param item PlotItem
   \sa insertItem()
 */
void QwtPolarItemDict::removeItem( QwtPolarItem* item )
{
    m_data->itemList.removeItem( item );
}

/*!
   Detach items from the dictionary

   \param metaObject If nullptr detach all items, otherwise only items
                     inheriting metaObject.
   \param autoDelete If true, delete all detached items
 */
void QwtPolarItemDict::detachItems( const QMetaObject* metaObject, bool autoDelete )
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
   \brief A QwtPolarItemList of all attached plot items.

   \return List of all attached plot items.
   \note Use caution when iterating these lists, as removing/detaching
        an item will invalidate the iterator.
        Instead you can place pointers to objects to be
        removed in a removal list, and traverse that list later.
 */
const QwtPolarItemList& QwtPolarItemDict::itemList() const
{
    return m_data->itemList;
}

/*!
   \return List of all attached polar plot items being derived from a
           specific class

   f.e itemList( &QwtPolarCurve::staticMetaObject ) returns a list with
   all items being derived from QwtPolarCurve.

   \param metaObject Meta object of an instance derived from QwtPolarItem
          or a static metaObject
 */
QwtPolarItemList QwtPolarItemDict::itemList( const QMetaObject* metaObject ) const
{
    if ( metaObject == nullptr )
        return m_data->itemList;

    QwtPolarItemList list;

    for ( auto* item : m_data->itemList )
    {
        if ( metaObject->cast( item ) )
            list += item;
    }

    return list;
}
