#ifndef FTPSERVER_H
#define FTPSERVER_H

#include <QTcpServer>
#include <QTcpSocket>
#include <QFile>
#include <QDir>
#include <QString>
#include <QTextStream>

class FTPServer : public QTcpServer {
    Q_OBJECT  

public:
    explicit FTPServer(QObject *parent = nullptr);
    ~FTPServer();

    bool startServer(int port);
    void setRootDirectory(const QString &directory);

protected:
    void incomingConnection(qintptr socketDescriptor) override;

private slots:
    void readClientData(QTcpSocket* clientSocket);
    void disconnectClient();

private:
    QString rootDirectory;
    QFile logFile;\
    QTcpSocket *clientSocket;

    void logMessage(const QString &message);
};

#endif // FTPSERVER_H
