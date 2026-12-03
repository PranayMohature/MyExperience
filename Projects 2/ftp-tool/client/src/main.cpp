#include "ftpClient.h"
#include <QApplication>
#include <iostream>

int main(int argc, char *argv[]) {
    QApplication app(argc, argv); 

    FTPClient client("127.0.0.1", 21);
    client.connect();
    client.selectFiles();
    client.transferFiles();

    return app.exec(); 
}
