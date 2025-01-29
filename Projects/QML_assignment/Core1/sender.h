#ifndef SENDER_H
#define SENDER_H

//#include "recieve.h"
#include <QObject>
#include<qdebug.h>

class Sender : public QObject
{
    Q_OBJECT

    Q_PROPERTY(int send READ send WRITE setSend NOTIFY sendChanged);
public:
    explicit Sender(QObject *parent = nullptr/*,Recieve *recieve = nullptr*/);

    int send() const;
    void setSend(int newSend);
    void setValue(int newValue);

signals:

    void sendChanged(int val);
private:
    int m_send;
};

#endif
