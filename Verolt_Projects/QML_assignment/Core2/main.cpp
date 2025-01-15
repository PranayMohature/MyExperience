#include "sender.h"
#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QQmlEngine>
#include "sender.h"
int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);
    //Sender s;
    QQmlApplicationEngine engine;

    //engine.rootContext()->setContextProperty("sender",&s);

    qmlRegisterType<Sender>("_sender",1,0,"Sender");

    const QUrl url(u"qrc:/Core2/main.qml"_qs);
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
