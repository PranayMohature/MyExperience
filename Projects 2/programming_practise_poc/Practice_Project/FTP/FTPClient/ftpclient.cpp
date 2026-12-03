#include "ftpclient.h"
#include <QHostAddress>
#include <QDataStream>
#include <QDebug>
#include <QCoreApplication>
#include <QFileInfo>

FTPClient::FTPClient(QObject *parent) : QObject(parent) {
    clientSocket = new QTcpSocket(this);

    connect(clientSocket, &QTcpSocket::connected, this, &FTPClient::onConnected);
    connect(clientSocket, &QTcpSocket::bytesWritten, this, &FTPClient::onBytesWritten);
    connect(clientSocket, SIGNAL(error(QAbstractSocket::SocketError)),
            this, SLOT(onError(QAbstractSocket::SocketError)));

}


void FTPClient::connectToServer(const QString &ip, quint16 port) {
    clientSocket->connectToHost(QHostAddress(ip), port);
}

void FTPClient::onConnected() {
    emit connectionSuccess();
}

void FTPClient::selectFiles(const QStringList &files) {
    selectedFiles = files;
}

void FTPClient::sendFiles() {
    if (clientSocket->state() != QAbstractSocket::ConnectedState) {
        emit connectionError("Not connected to server.");
        return;
    }

    for (const QString &filePath : selectedFiles) {
        QFile file(filePath);
        if (!file.open(QIODevice::ReadOnly)) {
            emit connectionError("Failed to open file: " + filePath);
            continue;
        }

        QByteArray fileData = file.readAll();
        qint64 totalBytes = fileData.size();
        qint64 bytesSent = 0;

        // Send file
        QByteArray header = "FileName:" + QFileInfo(filePath).fileName().toUtf8() + "\n";
        clientSocket->write(header);
        clientSocket->waitForBytesWritten();

        while (bytesSent < totalBytes) {
            qint64 chunkSize = qMin(qint64(4096), totalBytes - bytesSent);
            QByteArray chunk = fileData.mid(bytesSent, chunkSize);
            qint64 written = clientSocket->write(chunk);

            if (written == -1) {
                emit connectionError("Error sending file data.");
                file.close();
                return;
            }

            bytesSent += written;
            int progress = static_cast<int>((bytesSent * 100) / totalBytes);
            emit progressUpdated(progress);
            QCoreApplication::processEvents();
        }

        file.close();
    }

    emit progressUpdated(100);
    emit fileTransferComplete();
}

void FTPClient::onBytesWritten(qint64 bytes) {
    Q_UNUSED(bytes);
}

void FTPClient::onError(QAbstractSocket::SocketError) {
    emit connectionError(clientSocket->errorString());
}


FTPClient::~FTPClient() {
    delete clientSocket;
}
