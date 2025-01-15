// #include <QGuiApplication>
// #include <QQuickView>
// #include <QStringListModel>
// #include <QQmlEngine>
// #include <QQmlContext>
// #include <QQmlComponent>
// #include "recieve.h"
// #include "qqmlapplicationengine.h"


// int main(int argc, char *argv[])
// {
//     QGuiApplication app(argc, argv);

//     MyModel model ;

//     QQuickView view;
//     view.setResizeMode(QQuickView::SizeRootObjectToView) ;

//     QQmlContext *context = view.engine()->rootContext();
//     context->setContextProperty("_myModel", &model);


//     view.setSource(QUrl("qrc:/Models_in_CPP/main.qml"));
//     view.show();

//     QQmlApplicationEngine engine;

//     const QUrl url(u"qrc:/Models_in_CPP/main.qml"_qs);
//     QObject::connect(
//         &engine,
//         &QQmlApplicationEngine::objectCreated,
//         &app,
//         [url](QObject *obj, const QUrl &objUrl) {
//             if (!obj && url == objUrl)
//                 QCoreApplication::exit(-1);
//         },
//         Qt::QueuedConnection);
//     engine.load(url);

//     return app.exec();
// }

//////////////////////////////////////////////////////////////
#include "recieve.h"
#include <QGuiApplication>
#include <QQmlApplicationEngine>

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    QQmlApplicationEngine engine;
    qmlRegisterType<Recieve>("Reciever",1,2,"Recieve");
    const QUrl url(u"qrc:/Core5/main.qml"_qs);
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
