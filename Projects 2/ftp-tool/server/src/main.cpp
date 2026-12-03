#include <QCoreApplication>
#include "ftpServer.h"

int main(int argc, char *argv[]) {
    QCoreApplication app(argc, argv);

    FTPServer server;
    server.setRootDirectory("C:/ftp_root");

    int port = 21;
    if (!server.startServer(port)) {
        return 1;
    }

    return app.exec();
}
