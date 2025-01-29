#ifndef SENDER_H
#define SENDER_H

#include <QObject>

class Sender : public QObject
{
    Q_OBJECT

    Q_PROPERTY(int send READ send WRITE setSend NOTIFY sendChanged);
public:
    explicit Sender(QObject *parent = nullptr);

    int send() const;

    Q_INVOKABLE void changeVal(int n);

public slots:
    void setSend(int newSend);

signals:
    void sendChanged();
private:
    int m_send=10;
};

#endif // SENDER_H
