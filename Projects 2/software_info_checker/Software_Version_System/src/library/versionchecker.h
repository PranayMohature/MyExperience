#ifndef VERSIONCHECKER_H
#define VERSIONCHECKER_H

#include <QObject>
#include <QString>
#include <QJsonObject>
#include <QNetworkReply>
#include "encryptionhandler.h"
#include "queryresult.h"

namespace UTIL {

class VersionChecker : public QObject
{
    Q_OBJECT

public:
    explicit VersionChecker(QObject *parent = nullptr);

    // Synchronous version check
    QueryResult NewVersionCheck(const QString& product, int curMajor, int curMinor, int curPatch);
    QueryResult NewVersionCheck(int productId, int curMajor, int curMinor, int curPatch); // New method for product ID
    void NewVersionCheckAsync(const QString& product, int curMajor, int curMinor, int curPatch);
    void NewVersionCheckAsync(int productId, int curMajor, int curMinor, int curPatch); // New async method for product ID

signals:
    void versionCheckCompleted(const UTIL::QueryResult& result);
    void errorOccurred(const QString& errorMessage);

#if QT_VERSION < QT_VERSION_CHECK(5, 15, 0)
private slots:
    void handleNetworkError(QNetworkReply::NetworkError error);
#endif

private:
    void handleNetworkReply(QNetworkReply* reply);
    QJsonObject createRequestJson(const QString& product, int major, int minor, int patch);
    QJsonObject createRequestJson(int productId, int major, int minor, int patch); // New method
    QString createEncryptedRequest(const QString& product, int major, int minor, int patch);
    QString createEncryptedRequest(int productId, int major, int minor, int patch); // New method
    QueryResult parseEncryptedResponse(const QByteArray& responseData, const QString& expectedProduct);
    QueryResult parseEncryptedResponse(const QByteArray& responseData, int expectedProductId); // New method
    QueryResult parseResponseJson(const QJsonObject& json);
    void setupNetworkManager();

    class QNetworkAccessManager* networkManager_;
    EncryptionHandler* encryptionHandler_;
    QString serverUrl_ = "http://47.237.6.225:3333";// Default server URL               //KEPT FOR LOCAL "http://localhost:3000";
};

} // namespace UTIL

#endif // VERSIONCHECKER_H
