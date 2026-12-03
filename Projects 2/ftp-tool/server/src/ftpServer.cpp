#include "ftpServer.h"
#include <QDebug>
#include <iostream>

FTPServer::FTPServer(QObject *parent)
    : QTcpServer(parent), clientSocket(nullptr) { 
}

FTPServer::~FTPServer() {
    if (clientSocket) {
        clientSocket->close();
        delete clientSocket;
    }
}
bool FTPServer::startServer(int port) {
    if (!listen(QHostAddress::Any, port)) {
        qDebug() << "Server could not start!";
        return false;
    }
    qDebug() << "Server started on port" << port;
    return true;
}

void FTPServer::setRootDirectory(const QString &directory) {
    rootDirectory = directory;
}

void FTPServer::incomingConnection(qintptr socketDescriptor) {
    QTcpSocket* clientSocket = new QTcpSocket(this);

    if (!clientSocket->setSocketDescriptor(socketDescriptor)) {
        std::cerr << "Error: Could not set socket descriptor!" << std::endl;
        clientSocket->deleteLater();  // Delete if fails
        return;
    }

    std::cout << "Client connected: " 
              << clientSocket->peerAddress().toString().toStdString() 
              << std::endl;

    // Connect signals
    connect(clientSocket, &QTcpSocket::readyRead, this, [this, clientSocket]() {
        readClientData(clientSocket);
    });

    connect(clientSocket, &QTcpSocket::disconnected, clientSocket, &QTcpSocket::deleteLater);
}



void FTPServer::readClientData(QTcpSocket* clientSocket) {
    if (!clientSocket || !clientSocket->isOpen()) {
        std::cerr << "Error: Invalid client socket!" << std::endl;
        return;
    }

    //Read length
    qint32 filenameSize;
    clientSocket->read(reinterpret_cast<char*>(&filenameSize), sizeof(qint32));

    //Read filename
    QByteArray filenameData = clientSocket->read(filenameSize);
    QString filename = QString::fromUtf8(filenameData);

    std::cout << "Receiving file: " << filename.toStdString() << std::endl;

    //file content
    QByteArray fileData = clientSocket->readAll();

    //Save file with original name
    QString savePath = "C:/FTP_VScode/ftp_root/" + filename;
    QFile file(savePath);
    if (file.open(QIODevice::WriteOnly)) {
        file.write(fileData);
        file.close();
        std::cout << "Saved received file as: " << savePath.toStdString() << std::endl;
    } else {
        std::cerr << "Error: Could not save received file!" << std::endl;
    }
}
void FTPServer::disconnectClient() {
    logMessage("Client disconnected: " + clientSocket->peerAddress().toString());
    clientSocket->deleteLater();
    clientSocket = nullptr;
}

void FTPServer::logMessage(const QString &message) {
    qDebug() << message;
}