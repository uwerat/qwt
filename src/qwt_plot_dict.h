/******************************************************************************
 * Qwt Widget Library
 * Copyright (C) 1997   Josef Wilgen
 * Copyright (C) 2002   Uwe Rathmann
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the Qwt License, Version 1.0
 *****************************************************************************/

#ifndef QWT_PLOT_DICT
#define QWT_PLOT_DICT

#include "qwt_global.h"
#include "qwt_plot_item.h"

#include <qlist.h>
#include <memory>

typedef QList< QwtPlotItem* > QwtPlotItemList;
typedef QList< QwtPlotItem* >::ConstIterator QwtPlotItemIterator;

/*!
   \brief A dictionary for plot items

   QwtPlotDict organizes plot items in increasing z-order.
   If autoDelete() is enabled, all attached items will be deleted
   in the destructor of the dictionary.
   QwtPlotDict can be used to get access to all QwtPlotItem items - or all
   items of a specific type -  that are currently on the plot.

   \sa QwtPlotItem::attach(), QwtPlotItem::detach(), QwtPlotItem::z()
 */
class QWT_EXPORT QwtPlotDict
{
  public:
    explicit QwtPlotDict();
    virtual ~QwtPlotDict();

    void setAutoDelete( bool );
    bool autoDelete() const;

    const QwtPlotItemList& itemList() const;

    QwtPlotItemList itemList( const QMetaObject* ) const;

    template< typename T >
    QList< T* > itemList() const;

    void detachItems( bool autoDelete = true );
    void detachItems( const QMetaObject*, bool autoDelete = true );

    template< typename T >
    void detachItems( bool autoDelete = true );

  protected:
    void insertItem( QwtPlotItem* );
    void removeItem( QwtPlotItem* );

  private:
    class PrivateData;
    std::unique_ptr< PrivateData > m_data;
};

/*!
   \return List of all attached plot items of type T

   Derived types of T are included. T needs to inherit QwtPlotItem
   and to provide Qt meta-object information ( Q_OBJECT ).

   \sa itemList()
 */
template< typename T >
QList< T* > QwtPlotDict::itemList() const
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
void QwtPlotDict::detachItems( bool autoDelete )
{
    detachItems( &T::staticMetaObject, autoDelete );
}

/*!
   Detach all items from the dictionary

   \param autoDelete If true, delete all detached items
 */
inline void QwtPlotDict::detachItems( bool autoDelete )
{
    detachItems( nullptr, autoDelete );
}

#endif
