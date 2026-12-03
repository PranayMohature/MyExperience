#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <QDir>
#include <QTcpSocket>  
#include <QFile>       
#include <QByteArray>

#include "ftpClient.h"




FTPClient::FTPClient(const std::string& serverAddress, int port)
    : serverAddress(serverAddress), port(port) {}

bool FTPClient::connect() {
    std::cout << "Connecting to " << serverAddress << " on port " << port << "...\n";
    return true;
}

void FTPClient::selectFiles() {
    std::cout << "Selecting files for transfer...\n";
    QString directoryPath = "C:/FTP_VScode/file_send/";
    QDir dir(directoryPath);

    if (!dir.exists()) {
        std::cerr << "Error: Directory does not exist: " << directoryPath.toStdString() << std::endl;
        return;
    }

    QStringList files = dir.entryList(QDir::Files);
    if (files.isEmpty()) {
        std::cerr << "Error: No files found in directory: " << directoryPath.toStdString() << std::endl;
        return;
    }

    for (const QString& file : files) {
        QString fullPath = directoryPath + file;
        filesToTransfer.push_back(fullPath.toStdString());
        std::cout << "Selected file: " << fullPath.toStdString() << std::endl;
    }
}


void FTPClient::transferFiles() {
    std::cout << "Transferring files...\n";
    QTcpSocket socket;
    socket.connectToHost(QString::fromStdString(serverAddress), port);

    if (!socket.waitForConnected(3000)) {
        std::cerr << "Error: Could not connect to server!" << std::endl;
        return;
    }

    for (const auto& file : filesToTransfer) {
        QFile inputFile(QString::fromStdString(file));
        if (!inputFile.open(QIODevice::ReadOnly)) {
            std::cerr << "Error: Could not open file " << file << std::endl;
            continue;
        }

        // Extract filename
        QString filename = QFileInfo(inputFile).fileName();
        QByteArray filenameData = filename.toUtf8();
        QByteArray fileData = inputFile.readAll();

        // Send filename
        qint32 filenameSize = filenameData.size();
        socket.write(reinterpret_cast<char*>(&filenameSize), sizeof(qint32)); 
        socket.write(filenameData);
        socket.waitForBytesWritten();

        // Send file data
        socket.write(fileData);
        socket.waitForBytesWritten();
        
        std::cout << "Sent file: " << file << " (" << fileData.size() << " bytes)\n";
    }

    socket.disconnectFromHost();
}