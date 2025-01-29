#include "recieve.h"

Recieve::Recieve(QObject *parent)
    : QObject{parent}
{
    qDebug()<<"reciever";
}

int Recieve::get() const
{
    return m_get;
}

void Recieve::setGet(int newGet)
{
    if (m_get == newGet)
        return;
    //square=newGet*newGet;
    m_get = newGet;
    //m_get = square;
    //qDebug()<<m_get<<"recieved";
    emit getChanged();
}
