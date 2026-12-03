#ifndef FTPCLIENT_H
#define FTPCLIENT_H

#include <QObject>
#include <QTcpSocket>
#include <QFile>

class FTPClient : public QObject {
    Q_OBJECT

public:
    explicit FTPClient(QObject *parent = nullptr);
    ~FTPClient();

    void connectToServer(const QString &ip, quint16 port);
    void selectFiles(const QStringList &filePaths);
    void sendFiles();

signals:
    void connectionSuccess();
    void connectionError(QString error);
    void progressUpdated(int progress);
    void fileTransferComplete();

private slots:
    void onConnected();
    void onBytesWritten(qint64 bytes);
    void onError(QAbstractSocket::SocketError socketError);

private:
    QTcpSocket *clientSocket;
    QList<QFile*> fileQueue;
    QFile *currentFile;
    QStringList selectedFiles;
};

#endif // FTPCLIENT_H
