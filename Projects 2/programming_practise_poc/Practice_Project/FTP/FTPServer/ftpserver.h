#ifndef FTPSERVER_H
#define FTPSERVER_H

#include <QObject>
#include <QTcpServer>
#include <QTcpSocket>
#include <QFile>
#include <QList>

class FTPServer : public QObject {
    Q_OBJECT

public:
    explicit FTPServer(QObject *parent = nullptr);
    ~FTPServer();

    void startServer(quint16 port);
    void setRootDirectory(const QString &dir);

signals:
    void clientConnected(QString clientInfo);
    void fileReceived(QString fileName);
    void serverError(QString error);

private slots:
    void onNewConnection();
    void onReadyRead();
    void onClientDisconnected();

private:
    QTcpServer *server;
    QList<QTcpSocket*> clients;
    QString rootDirectory;
    QFile receivedFile;
    QFile currentFile;
    QString currentFileName;


};

#endif // FTPSERVER_H
