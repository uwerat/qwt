/******************************************************************************
 * QwtPolar Widget Library
 * Copyright (C) 2008   Uwe Rathmann
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the Qwt License, Version 1.0
 *****************************************************************************/

#ifndef QWT_POLAR_ITEMDICT_H
#define QWT_POLAR_ITEMDICT_H

#include "qwt_global.h"
#include "qwt_polar_item.h"

#include <qlist.h>
#include <memory>

typedef QList< QwtPolarItem* >::ConstIterator QwtPolarItemIterator;
typedef QList< QwtPolarItem* > QwtPolarItemList;

/*!
   \brief A dictionary for polar plot items

   QwtPolarItemDict organizes polar plot items in increasing z-order.
   If autoDelete() is enabled, all attached items will be deleted
   in the destructor of the dictionary.

   \sa QwtPolarItem::attach(), QwtPolarItem::detach(), QwtPolarItem::z()
 */
class QWT_EXPORT QwtPolarItemDict
{
  public:
    explicit QwtPolarItemDict();
    ~QwtPolarItemDict();

    void setAutoDelete( bool );
    bool autoDelete() const;

    const QwtPolarItemList& itemList() const;

    QwtPolarItemList itemList( const QMetaObject* ) const;

    template< typename T >
    QList< T* > itemList() const;

    void detachItems( bool autoDelete = true );
    void detachItems( const QMetaObject*, bool autoDelete = true );

    template< typename T >
    void detachItems( bool autoDelete = true );

  protected:
    void insertItem( QwtPolarItem* );
    void removeItem( QwtPolarItem* );

  private:
    class PrivateData;
    std::unique_ptr< PrivateData > m_data;
};

/*!
   \return List of all attached polar plot items of type T

   Derived types of T are included. T needs to inherit QwtPolarItem
   and to provide Qt meta-object information ( Q_OBJECT ).

   \sa itemList()
 */
template< typename T >
QList< T* > QwtPolarItemDict::itemList() const
{
    const auto allItems = itemList();

    QList< T* > items;

    for ( auto* item : allItems )
    {
        if ( T* typedItem = qobject_cast< T* >( item ) )
            items += typedItem;
    }

    return items;
}

template< typename T >
void QwtPolarItemDict::detachItems( bool autoDelete )
{
    detachItems( &T::staticMetaObject, autoDelete );
}

/*!
   Detach all items from the dictionary

   \param autoDelete If true, delete all detached items
 */
inline void QwtPolarItemDict::detachItems( bool autoDelete )
{
    detachItems( nullptr, autoDelete );
}

#endif
