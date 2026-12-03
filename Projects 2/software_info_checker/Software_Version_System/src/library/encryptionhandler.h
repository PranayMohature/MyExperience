#ifndef ENCRYPTIONHANDLER_H
#define ENCRYPTIONHANDLER_H

#include <QObject>
#include <QString>
#include <QByteArray>
#include <QJsonObject>
#include <QJsonDocument>
#include <QDateTime>
#include <QCryptographicHash>

#if QT_VERSION >= QT_VERSION_CHECK(5, 10, 0)
#include <QRandomGenerator>
#else
#include <QTime>
#endif

namespace UTIL {

class EncryptionHandler : public QObject
{
    Q_OBJECT

public:
    explicit EncryptionHandler(QObject *parent = nullptr);
    ~EncryptionHandler();

    // Main encryption methods
    QString encryptData(const QJsonObject& data);
    QJsonObject decryptData(const QString& encryptedHex);

    // Version check specific methods
    QString encryptVersionRequest(const QString& product, int major, int minor, int patch);
    QString encryptVersionRequest(int productId, int major, int minor, int patch); // New method for product ID
    QJsonObject decryptVersionResponse(const QString& encryptedHex);

    // Validation
    bool isValidEncryptedData(const QString& encryptedHex);

private:
    QByteArray encryptionKey_;

    void initializeEncryptionKey();
    bool loadKeyFromResource();

    // AES encryption/decryption core
    QByteArray encryptAES(const QByteArray& data, const QByteArray& key, const QByteArray& iv);
    QByteArray decryptAES(const QByteArray& encryptedData, const QByteArray& key, const QByteArray& iv);
    QByteArray generateRandomIV();

    // Helper methods
    QByteArray hexToBytes(const QString& hex);
    QString bytesToHex(const QByteArray& bytes);
    QByteArray pkcs7Pad(const QByteArray& data);
    QByteArray pkcs7Unpad(const QByteArray& data);
};

} // namespace UTIL

#endif // ENCRYPTIONHANDLER_H
