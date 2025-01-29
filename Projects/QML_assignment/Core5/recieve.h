// #ifndef MYMODEL_H
// #define MYMODEL_H

// #include <QObject>

// #include <QAbstractListModel>
// #include <QColor>


// struct Data{
//     Data(){}
//     Data(const QString& name , const QString& chart , double price)
//         : name(name) , chart(chart) , price(price) {}

//     QString name;
//     QString chart;
//     double price;

// };

// class MyModel : public QAbstractListModel
// {
//     Q_OBJECT


// public:
//     enum Roles {
//         NameRole = Qt::UserRole,
//         ChartRole,
//         PriceRole
//     };


//     explicit MyModel(QObject *parent = nullptr);

//     int rowCount(const QModelIndex& parent) const override;
//     QVariant data(const QModelIndex& index , int role = Qt::DisplayRole) const override;
//     QHash<int, QByteArray> roleNames() const override ;

// public slots:
//     // void duplicateData(int row);
//     // void removeData(int row);

// private slots:
//     void Price();

// private:
//     QVector< Data > m_data;

// signals:
// };

// #endif // MyMODEL_H

////////////////////////////////////////////////////////
#ifndef RECIEVE_H
#define RECIEVE_H

#include <QObject>
#include <QAbstractListModel>

class Recieve : public QAbstractListModel
{
    Q_OBJECT
public:
    explicit Recieve(QObject *parent = nullptr);

    int rowCount(const QModelIndex &parent=QModelIndex())const override;
    QVariant data(const QModelIndex &index,int role=Qt::DisplayRole)const override;
    bool setData(const QModelIndex &index,const QVariant &value,int role=Qt::EditRole)override;
    bool insertRows(int row,int count,const QModelIndex &parent=QModelIndex())override;
    //bool removeRows(int row,int count,const QModelIndex &parent=QModelIndex())override;
    Qt::ItemFlags flags(const QModelIndex &index)const override;

    Q_INVOKABLE void add(const QString &item);
    //Q_INVOKABLE void remove(const int &itm);
    Q_INVOKABLE void updateData(int index, const QString &value);

private:
    QStringList m_data;
signals:
};

#endif // RECIEVE_H
