#include "ftpserver.h"
#include <QDir>
#include <QDebug>
#include <QDateTime>

FTPServer::FTPServer(QObject *parent) : QObject(parent) {
    server = new QTcpServer(this);
    connect(server, &QTcpServer::newConnection, this, &FTPServer::onNewConnection);
}

FTPServer::~FTPServer() {
    for (QTcpSocket *client : clients) {
        client->disconnectFromHost();
        client->deleteLater();
    }
    delete server;
}

void FTPServer::startServer(quint16 port) {
    if (!server->listen(QHostAddress::Any, port)) {
        emit serverError("Server failed to start: "+ port + server->errorString());
    }
}

void FTPServer::setRootDirectory(const QString &dir) {
    rootDirectory = dir;
}

void FTPServer::onNewConnection() {
    QTcpSocket *clientSocket = server->nextPendingConnection();
    clients.append(clientSocket);

    connect(clientSocket, &QTcpSocket::readyRead, this, &FTPServer::onReadyRead);
    connect(clientSocket, &QTcpSocket::disconnected, this, &FTPServer::onClientDisconnected);

    emit clientConnected(clientSocket->peerAddress().toString());
}

void FTPServer::onReadyRead() {
    QTcpSocket *socket = qobject_cast<QTcpSocket *>(sender());
    if (!socket) return;

    while (socket->bytesAvailable()) {
        QByteArray data = socket->readLine();

        //filename
        if (data.startsWith("FileName:")) {
            currentFileName = QString(data).mid(9).trimmed();
            currentFile.setFileName(rootDirectory + "/" + currentFileName);

            if (!currentFile.open(QIODevice::WriteOnly)) {
                emit serverError("Failed to open file : " + currentFile.fileName());
                return;
            }
        } else {
            if (currentFile.isOpen()) {
                currentFile.write(data);
            }
        }
    }

    if (currentFile.isOpen()) {
        currentFile.close();
        emit fileReceived(currentFile.fileName());
    }
}

void FTPServer::onClientDisconnected() {
    QTcpSocket *client = qobject_cast<QTcpSocket*>(sender());
    if (client) {
        clients.removeAll(client);
        client->deleteLater();
    }
}
