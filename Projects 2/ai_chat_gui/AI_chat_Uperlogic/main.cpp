#include <QApplication>
#include <QStyleFactory>
#include <QMainWindow>
#include "aichatfactory.h"
#include "chattypes.h"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    a.setApplicationName("AI Chat Uperlogic");
    a.setOrganizationName("Uperlogic");
    a.setApplicationVersion("1.0.0");
    a.setStyle(QStyleFactory::create("Fusion"));

    // Register library metatypes
    qRegisterMetaType<AiChat::ChatReply>("AiChat::ChatReply");
    qRegisterMetaType<AiChat::ConnectionStatus>("AiChat::ConnectionStatus");

    QMainWindow window;
    window.setWindowTitle("AI Chat - Uperlogic");
    window.setCentralWidget(AiChat::CreateChatAIWidget(&window));
    window.resize(420, 650);
    window.show();

    return a.exec();
}
