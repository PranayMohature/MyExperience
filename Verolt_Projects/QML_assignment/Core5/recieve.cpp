// #include "recieve.h"

// #include <QByteArray>
// #include <QTimer>
// #include <cstdlib>
// #include <QtMath>


// MyModel::MyModel(QObject *parent)
//     : QAbstractListModel{parent}
// {
//     m_data
//         << Data("Croma" , "" , 1007.85)
//         << Data("Reliance Digital" , "" , 2931.15)
//         << Data("Unicorn" , "" , 1517.05)
//         << Data("Offline Store" , "" , 2230.70);

//     QTimer *growthTimer = new QTimer(this);
//     connect(growthTimer, &QTimer::timeout , this, &MyModel::growPrice);
//     growthTimer-> start(2000);
// }


// int MyModel::rowCount(const QModelIndex& parent) const
// {
//     if(parent.isValid())
//         return 0;

//     return m_data.count();

// }

// QVariant MyModel::data(const QModelIndex& index , int role) const
// {
//     if(!index.isValid())
//         return QVariant();

//     const Data &data = m_data.at(index.row());
//     if( role == NameRole ){
//         return data.name;
//     }

//     else if( role == ChartRole){
//         return data.chart;
//     }
//     else if( role == PriceRole){
//         return data.price;
//     }

//     else
//         return QVariant();

// }


// QHash<int , QByteArray> MyModel::roleNames() const
// {
//     static QHash<int , QByteArray> mapping {
//         {NameRole , "name"},
//         {ChartRole, "chart"},
//         {PriceRole, "price"}
//     };
//     return mapping;

// }


// // void MyModel::duplicateData(int row)
// // {
// //     if (row < 0 || row >= m_data.count())
// //         return;

// //     const Data data = m_data[row];
// //     const int rowOfInsert = row + 1;

// //     beginInsertRows(QModelIndex(), rowOfInsert, rowOfInsert);
// //     m_data.insert(rowOfInsert, data);
// //     endInsertRows();
// // }



// // void MyModel::removeData(int row)
// // {
// //     if (row < 0 || row >= m_data.count())
// //         return;

// //     beginRemoveRows(QModelIndex(), row, row);
// //     m_data.removeAt(row);
// //     endRemoveRows();
// // }


// void MyModel::Price()
// {
//     const double growthFactor = 0.01 / RAND_MAX;

//     const int count = m_data.count();
//     for (int i = 0; i < count; ++i) {
//         m_data[i].price += m_data[i].price * rand() * growthFactor;
//     }

//     const QModelIndex startIndex = index(0, 0);
//     const QModelIndex endIndex   = index(count - 1, 0);

//     emit dataChanged(startIndex, endIndex, QVector<int>() << PriceRole);
// }


/////////////////////////////////////////////////////////////////////
#include "recieve.h"

Recieve::Recieve(QObject *parent)
    : QAbstractListModel{parent}
{}

int Recieve::rowCount(const QModelIndex &parent)const{
    if (parent.isValid()){
        return 0;
    }
    return m_data.count();
}

QVariant Recieve::data(const QModelIndex &index,int role)const{
    if(!index.isValid()){
        return QVariant();
    }
    if(index.row()>=m_data.count()|| index.row()<0){
        return QVariant();
    }
    if(role==Qt::DisplayRole){
        return m_data.at(index.row());
    }
    else{
        return QVariant();
    }
}

bool Recieve::setData(const QModelIndex &index,const QVariant &value,int role){
    if(index.isValid() && role ==Qt::EditRole){
        m_data[index.row()]=value.toString();
        emit dataChanged(index,index,QVector<int>()<<role);
        return true;
    }
    return false;
}


Qt::ItemFlags Recieve::flags(const QModelIndex &index) const
{
    if (!index.isValid())
        return Qt::NoItemFlags;

    return Qt::ItemIsEditable | Qt::ItemIsEnabled | Qt::ItemIsSelectable;
}

bool Recieve::insertRows(int row,int count,const QModelIndex &parent){
    beginInsertRows(parent,row,row+count-1);
    for(int i=0;i<count;i++){
        m_data.insert(row,"");
    }
    endInsertRows();
    return true;
}
// bool Recieve::removeRows(int row,int count,const QModelIndex &parent){
//     beginRemoveRows(parent,row,row+count-1);
//     for(int i=0;i<count;i++){
//         m_data.removeAt(row);
//     }
//     endRemoveRows();
//     return true;
// }

void Recieve::add(const QString &item){
    int row = m_data.count();
    insertRows(row, 1);
    QModelIndex index = createIndex(row, 0);
    setData(index, item);
}
// void Recieve::remove(const int &itm){
//     int row = m_data.count();
//     removeRows(row, itm);
//     // QModelIndex index = createIndex(row, 0);
//     // setData(index, itm);
// }

void Recieve::updateData(int index, const QString &value)
{
    if (index >= 0 && index < m_data.count()) {
        QModelIndex modelIndex = createIndex(index, 0);
        setData(modelIndex, value);
    }
}
