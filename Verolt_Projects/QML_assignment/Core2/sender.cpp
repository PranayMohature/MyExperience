#include "sender.h"

Sender::Sender(QObject *parent)
    : QObject{parent}
{

}

int Sender::send() const
{
    return m_send;
}

void Sender::setSend(int newSend)
{
    if (m_send == newSend)
        return;
    m_send += newSend;
    emit sendChanged();
}


//invokable function
void Sender::changeVal(int n){
    m_send += n*2;
    emit sendChanged();
}
