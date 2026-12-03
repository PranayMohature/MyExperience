#include "versionchecker.h"
#include <QNetworkAccessManager>
#include <QNetworkRequest>
#include <QNetworkReply>
#include <QJsonDocument>
#include <QJsonObject>
#include <QEventLoop>
#include <QJsonArray>
#include <QUrl>
#include <QDebug>

namespace UTIL {

VersionChecker::VersionChecker(QObject *parent)
    : QObject(parent), networkManager_(nullptr), encryptionHandler_(nullptr)
{
    setupNetworkManager();
    encryptionHandler_ = new EncryptionHandler(this);
}

void VersionChecker::setupNetworkManager()
{
    if (!networkManager_) {
        networkManager_ = new QNetworkAccessManager(this);
        connect(networkManager_, &QNetworkAccessManager::finished,
                this, &VersionChecker::handleNetworkReply);
    }
}

QueryResult VersionChecker::NewVersionCheck(const QString& product, int curMajor, int curMinor, int curPatch)
{
    QEventLoop loop;
    QueryResult result;

    // Lambda to handle async completion
    auto connection = connect(this, &VersionChecker::versionCheckCompleted,
                              [&loop, &result](const QueryResult& res) {
                                  result = res;
                                  loop.quit();
                              });

    // Start async check
    NewVersionCheckAsync(product, curMajor, curMinor, curPatch);

    // Wait for completion
    loop.exec();
    disconnect(connection);

    return result;
}

QueryResult VersionChecker::NewVersionCheck(int productId, int curMajor, int curMinor, int curPatch)
{
    QEventLoop loop;
    QueryResult result;

    // Lambda to handle async completion
    auto connection = connect(this, &VersionChecker::versionCheckCompleted,
                              [&loop, &result](const QueryResult& res) {
                                  result = res;
                                  loop.quit();
                              });

    // Start async check
    NewVersionCheckAsync(productId, curMajor, curMinor, curPatch);

    // Wait for completion
    loop.exec();
    disconnect(connection);

    return result;
}

void VersionChecker::NewVersionCheckAsync(const QString& product, int curMajor, int curMinor, int curPatch)
{
    if (!networkManager_) {
        setupNetworkManager();
    }

    QString encryptedCommand = createEncryptedRequest(product, curMajor, curMinor, curPatch);

    QJsonObject requestJson;
    requestJson["ID"] = product;
    requestJson["COMMAND"] = encryptedCommand;

    QJsonDocument doc(requestJson);
    QByteArray jsonData = doc.toJson();

    QUrl url(serverUrl_ + "/version");
    QNetworkRequest request(url);
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");

    qDebug() << "Sending request for version check :[encrypted]";

    QNetworkReply* reply = networkManager_->post(request, jsonData);

#if QT_VERSION >= QT_VERSION_CHECK(5, 15, 0)
    // Modern Qt - use errorOccurred signal
    connect(reply, &QNetworkReply::errorOccurred, this, [this, reply](QNetworkReply::NetworkError error) {
        QueryResult result;
        result.res_ = QueryResult::RES_ERROR;
        result.error_message_ = "Network error: " + reply->errorString();
        emit versionCheckCompleted(result);
        reply->deleteLater();
    });
#else
    // Legacy Qt - use error signal (deprecated in newer versions)
    connect(reply, SIGNAL(error(QNetworkReply::NetworkError)),
            this, SLOT(handleNetworkError(QNetworkReply::NetworkError)));
#endif
}

void VersionChecker::NewVersionCheckAsync(int productId, int curMajor, int curMinor, int curPatch)
{
    if (!networkManager_) {
        setupNetworkManager();
    }

    QString encryptedCommand = createEncryptedRequest(productId, curMajor, curMinor, curPatch);

    QJsonObject requestJson;
    requestJson["ID"] = QString::number(productId); // Send as string
    requestJson["COMMAND"] = encryptedCommand;

    QJsonDocument doc(requestJson);
    QByteArray jsonData = doc.toJson();

    QUrl url(serverUrl_ + "/version");
    QNetworkRequest request(url);
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");

    qDebug() << "Sending request for version check with product ID:" << productId;

    QNetworkReply* reply = networkManager_->post(request, jsonData);

// Error handling for Qt 5.6.3 compatibility
#if QT_VERSION >= QT_VERSION_CHECK(5, 15, 0)
    connect(reply, &QNetworkReply::errorOccurred, this, [this, reply](QNetworkReply::NetworkError error) {
        QueryResult result;
        result.res_ = QueryResult::RES_ERROR;
        result.error_message_ = "Network error: " + reply->errorString();
        emit versionCheckCompleted(result);
        reply->deleteLater();
    });
#else
    connect(reply, SIGNAL(error(QNetworkReply::NetworkError)),
            this, SLOT(handleNetworkError(QNetworkReply::NetworkError)));
#endif
}

#if QT_VERSION < QT_VERSION_CHECK(5, 15, 0)
void VersionChecker::handleNetworkError(QNetworkReply::NetworkError error)
{
    QNetworkReply* reply = qobject_cast<QNetworkReply*>(sender());
    if (reply) {
        QueryResult result;
        result.res_ = QueryResult::RES_ERROR;
        result.error_message_ = "Network error: " + reply->errorString();
        emit versionCheckCompleted(result);
        reply->deleteLater();
    }
}
#endif

QJsonObject VersionChecker::createRequestJson(const QString& product, int major, int minor, int patch)
{
    QJsonObject json;
    json["cmd"] = "VERSION";
    json["ID"] = product;
    json["major"] = major;
    json["minor"] = minor;
    json["patch"] = patch;

    return json;
}

QJsonObject VersionChecker::createRequestJson(int productId, int major, int minor, int patch)
{
    QJsonObject json;
    json["cmd"] = "VERSION";
    json["ID"] = QString::number(productId); // Send as string
    json["major"] = major;
    json["minor"] = minor;
    json["patch"] = patch;

    return json;
}

QString VersionChecker::createEncryptedRequest(const QString& product, int major, int minor, int patch)
{
    return encryptionHandler_->encryptVersionRequest(product, major, minor, patch);
}

QString VersionChecker::createEncryptedRequest(int productId, int major, int minor, int patch)
{
    return encryptionHandler_->encryptVersionRequest(productId, major, minor, patch);
}

void VersionChecker::handleNetworkReply(QNetworkReply* reply)
{
    QueryResult result;

    if (reply->error() == QNetworkReply::NoError) {
        QByteArray responseData = reply->readAll();

        // Parse the outer JSON to get ID
        QJsonParseError parseError;
        QJsonDocument outerDoc = QJsonDocument::fromJson(responseData, &parseError);

        if (parseError.error != QJsonParseError::NoError || !outerDoc.isObject()) {
            result.res_ = QueryResult::RES_ERROR;
            result.error_message_ = "Invalid response format";
            emit versionCheckCompleted(result);
            reply->deleteLater();
            return;
        }

        QJsonObject outerJson = outerDoc.object();
        QString responseId = outerJson["ID"].toString();

        // Check if the ID is numeric (product ID) or string (product name)
        bool isNumericId;
        int productId = responseId.toInt(&isNumericId);

        if (isNumericId) {
            result = parseEncryptedResponse(responseData, productId);
        } else {
            result = parseEncryptedResponse(responseData, responseId);
        }
    } else {
        result.res_ = QueryResult::RES_ERROR;
        result.error_message_ = "Network error: " + reply->errorString();
    }

    emit versionCheckCompleted(result);
    reply->deleteLater();
}

QueryResult VersionChecker::parseEncryptedResponse(const QByteArray& responseData, const QString& expectedProduct)
{
    QueryResult result;

    QJsonParseError parseError;
    QJsonDocument doc = QJsonDocument::fromJson(responseData, &parseError);

    if (parseError.error != QJsonParseError::NoError) {
        result.res_ = QueryResult::RES_ERROR;
        result.error_message_ = "JSON parse error: " + parseError.errorString();
        return result;
    }

    if (!doc.isObject()) {
        result.res_ = QueryResult::RES_ERROR;
        result.error_message_ = "Invalid JSON response format";
        return result;
    }

    QJsonObject json = doc.object();

    // Verify product ID matches
    QString responseProduct = json["ID"].toString();
    if (responseProduct != expectedProduct) {
        result.res_ = QueryResult::RES_ERROR;
        result.error_message_ = "Product ID mismatch in response";
        return result;
    }

    // Decrypt the response
    QString encryptedResponse = json["RESPONSE"].toString();
    if (encryptedResponse.isEmpty()) {
        result.res_ = QueryResult::RES_ERROR;
        result.error_message_ = "Missing encrypted response data";
        return result;
    }

    try {
        QJsonObject decryptedJson = encryptionHandler_->decryptVersionResponse(encryptedResponse);
        return parseResponseJson(decryptedJson);
    } catch (const std::exception& e) {
        result.res_ = QueryResult::RES_ERROR;
        result.error_message_ = QString("Decryption error: ") + e.what();
        return result;
    }
}

QueryResult VersionChecker::parseEncryptedResponse(const QByteArray& responseData, int expectedProductId)
{
    QueryResult result;

    QJsonParseError parseError;
    QJsonDocument doc = QJsonDocument::fromJson(responseData, &parseError);

    if (parseError.error != QJsonParseError::NoError) {
        result.res_ = QueryResult::RES_ERROR;
        result.error_message_ = "JSON parse error: " + parseError.errorString();
        return result;
    }

    if (!doc.isObject()) {
        result.res_ = QueryResult::RES_ERROR;
        result.error_message_ = "Invalid JSON response format";
        return result;
    }

    QJsonObject json = doc.object();

    // Verify product ID matches
    QString responseIdStr = json["ID"].toString();
    bool isNumeric;
    int responseProductId = responseIdStr.toInt(&isNumeric);

    if (!isNumeric || responseProductId != expectedProductId) {
        result.res_ = QueryResult::RES_ERROR;
        result.error_message_ = "Product ID mismatch in response";
        return result;
    }

    // Decrypt the response
    QString encryptedResponse = json["RESPONSE"].toString();
    if (encryptedResponse.isEmpty()) {
        result.res_ = QueryResult::RES_ERROR;
        result.error_message_ = "Missing encrypted response data";
        return result;
    }

    try {
        QJsonObject decryptedJson = encryptionHandler_->decryptVersionResponse(encryptedResponse);
        return parseResponseJson(decryptedJson);
    } catch (const std::exception& e) {
        result.res_ = QueryResult::RES_ERROR;
        result.error_message_ = QString("Decryption error: ") + e.what();
        return result;
    }
}

QueryResult VersionChecker::parseResponseJson(const QJsonObject& json)
{
    QueryResult result;

    // Parse status
    if (json.contains("status") && json["status"].isDouble()) {
        int status = json["status"].toInt();
        result.res_ = static_cast<QueryResult::RESPONSE>(status);
    } else {
        result.res_ = QueryResult::RES_ERROR;
        result.error_message_ = "Missing status field in response";
        return result;
    }

    // Parse error message if present
    if (json.contains("error") && json["error"].isString()) {
        result.error_message_ = json["error"].toString();
    }

    // Parse download link
    if (json.contains("link") && json["link"].isString()) {
        result.download_link_ = json["link"].toString();
    }

    // Parse new version string (if provided)
    if (json.contains("new_version") && json["new_version"].isString()) {
        QString versionStr = json["new_version"].toString();
        QStringList parts = versionStr.split('.');
        if (parts.size() >= 3) {
            result.major_ = parts[0].toInt();
            result.minor_ = parts[1].toInt();
            result.patch_ = parts[2].toInt();
        }
    }

    return result;
}

}
