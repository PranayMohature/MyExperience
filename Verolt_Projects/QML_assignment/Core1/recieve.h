#ifndef RECIEVE_H
#define RECIEVE_H

#include <QObject>
#include<QDebug>

class Recieve : public QObject
{
    Q_OBJECT

    Q_PROPERTY(int get READ get WRITE setGet NOTIFY getChanged)

public:
    explicit Recieve(QObject *parent = nullptr);

    int get() const;
    void setGet(int newGet);

signals:
    void getChanged();
private:
    int m_get;
    int square;
};

#endif
