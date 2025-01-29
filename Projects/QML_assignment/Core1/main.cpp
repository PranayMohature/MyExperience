#include "recieve.h"
#include "sender.h"
#include <QGuiApplication>
#include <QQmlApplicationEngine>

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    Sender s1;
    Recieve r1;
    QObject::connect(&s1, &Sender::sendChanged, &r1, &Recieve::setGet);
    s1.setSend(10);

    qDebug()<<"recieved"<<r1.get();
    // Sender *s1=new Sender;
    // Recieve *r1=new Recieve;
    // QObject::connect(s1, &Sender::sendChanged, r1, &Recieve::setGet);
    // s1->setSend(50);

    QQmlApplicationEngine engine;
    const QUrl url(u"qrc:/Core1/main.qml"_qs);
    QObject::connect(
        &engine,
        &QQmlApplicationEngine::objectCreated,
        &app,
        [url](QObject *obj, const QUrl &objUrl) {
            if (!obj && url == objUrl)
                QCoreApplication::exit(-1);
        },
        Qt::QueuedConnection);
    engine.load(url);

    return app.exec();
}
