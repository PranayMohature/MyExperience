#include "sender.h"

Sender::Sender(QObject *parent)
    : QObject{parent}
{
    qDebug()<<"sender";
    //QObject::connect(this, &Sender::sendChanged, this, &Recieve::setGet);

        QObject::connect(this, &Sender::sendChanged,this, &Sender::setValue);
}

int Sender::send() const
{
    return m_send;
}

void Sender::setSend(int newSend)
{
    //newSend=10;
    if (m_send == newSend)
        return;
    m_send = newSend;
    qDebug()<<m_send<<"<-sended";
    emit sendChanged(m_send);
}

void Sender:: setValue(int newValue){
    qDebug()<<"(SEND)recieved -> "<<newValue;
}
