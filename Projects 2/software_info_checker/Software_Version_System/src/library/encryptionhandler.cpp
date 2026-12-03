#include "encryptionhandler.h"
#include <QDebug>
#include <QSettings>
#include <QFile>
#include <QDir>
#include <QCoreApplication>
#include <stdexcept>
#include <QResource>
#include <QBuffer>
#include <QCryptographicHash>
#include <QTextStream>

static void initEncryptionResources()
{
    Q_INIT_RESOURCE(encryption_config);
}

namespace UTIL {

EncryptionHandler::EncryptionHandler(QObject *parent)
    : QObject(parent)
{
    initializeEncryptionKey();
}

EncryptionHandler::~EncryptionHandler()
{
    encryptionKey_.fill('0');
}

void EncryptionHandler::initializeEncryptionKey()
{
    initEncryptionResources();
    // Try environment variable first (for override)
    QByteArray envKey = qgetenv("VERSION_CHECKER_ENCRYPTION_KEY");
    if (!envKey.isEmpty()) {
        envKey = envKey.trimmed().replace("\"", "");
        encryptionKey_ = QByteArray::fromHex(envKey);
        if (encryptionKey_.size() == 32) {
            qDebug() << "Using encryption key from environment variable";
            return;
        }
    }

    if (loadKeyFromResource()) {
        return;
    }
    throw std::runtime_error("Failed to initialize encryption key");
}

bool EncryptionHandler::loadKeyFromResource()
{
    try {
        // Load from Qt resource
        QFile resourceFile(":/encryption/config.ini");
        if (!resourceFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
            qDebug() << "Resource file cannot be opened. Error:" << resourceFile.errorString();
            return false;
        }

        QTextStream in(&resourceFile);
        QString content = in.readAll();
        resourceFile.close();

        // Parse the INI content manually
        QString keyHex;
        QStringList lines = content.split('\n');
        for (const QString& line : static_cast<const QStringList&>(lines)){
            if (line.startsWith("key=")) {
                keyHex = line.mid(4).trimmed();
                break;
            }
        }

        if (!keyHex.isEmpty()) {
            encryptionKey_ = QByteArray::fromHex(keyHex.toUtf8());
            if (encryptionKey_.size() == 32) {
                return true;
            } else {
                qDebug() << "✗ Key size incorrect:" << encryptionKey_.size();
            }
        } else {
            qDebug() << "✗ No key found in resource file";
        }
    } catch (const std::exception& e) {
        qWarning() << "Error loading from resource:" << e.what();
    }

    return false;
}

QByteArray EncryptionHandler::generateRandomIV()
{
    QByteArray iv(16, 0);

#if QT_VERSION >= QT_VERSION_CHECK(5, 10, 0)
    // Modern Qt (5.10+) - use QRandomGenerator
    for (int i = 0; i < 16; ++i) {
        iv[i] = static_cast<char>(QRandomGenerator::global()->generate() & 0xFF);
    }
#else
    // Legacy Qt (5.6.3) - use old random methods
    static bool seeded = false;
    if (!seeded) {
        qsrand(QTime::currentTime().msec());
        seeded = true;
    }

    for (int i = 0; i < 16; ++i) {
        iv[i] = static_cast<char>(qrand() & 0xFF);
    }

    // Add additional entropy
    QByteArray seed = QByteArray::number(QDateTime::currentMSecsSinceEpoch());
    QByteArray hash = QCryptographicHash::hash(seed, QCryptographicHash::Md5);

    for (int i = 0; i < 16 && i < hash.size(); ++i) {
        iv[i] = static_cast<char>(iv[i] ^ hash[i]);
    }
#endif

    return iv;
}

QByteArray EncryptionHandler::pkcs7Pad(const QByteArray& data)
{
    int padLen = 16 - (data.size() % 16);
    QByteArray padded = data;
    padded.append(QByteArray(padLen, static_cast<char>(padLen)));
    return padded;
}

QByteArray EncryptionHandler::pkcs7Unpad(const QByteArray& data)
{
    if (data.isEmpty()) return data;

    int padLen = static_cast<unsigned char>(data[data.size() - 1]);
    if (padLen > 0 && padLen <= 16 && data.size() >= padLen) {
        bool validPadding = true;
        for (int i = data.size() - padLen; i < data.size(); ++i) {
            if (static_cast<unsigned char>(data[i]) != padLen) {
                validPadding = false;
                break;
            }
        }
        if (validPadding) {
            return data.left(data.size() - padLen);
        }
    }
    throw std::runtime_error("Invalid PKCS7 padding");
}


QByteArray EncryptionHandler::encryptAES(const QByteArray& data, const QByteArray& key, const QByteArray& iv)
{
    QByteArray paddedData = pkcs7Pad(data);
    QByteArray encrypted;

    for (int i = 0; i < paddedData.size(); i += 16) {
        QByteArray block = paddedData.mid(i, 16);
        QByteArray encryptedBlock(16, 0);

        for (int j = 0; j < 16; ++j) {
            quint8 byte = static_cast<quint8>(block[j]);
            byte ^= static_cast<quint8>(key[j % key.size()]);
            byte ^= static_cast<quint8>(iv[j % iv.size()]);
            byte = (byte + j + (i / 16)) & 0xFF;
            byte ^= static_cast<quint8>(key[(j + 7) % key.size()]);
            byte = ((byte << 4) | (byte >> 4)) & 0xFF;
            encryptedBlock[j] = static_cast<char>(byte);
        }
        encrypted.append(encryptedBlock);
    }

    return encrypted;
}

QByteArray EncryptionHandler::decryptAES(const QByteArray& encryptedData, const QByteArray& key, const QByteArray& iv)
{
    QByteArray decrypted;

    for (int i = 0; i < encryptedData.size(); i += 16) {
        QByteArray block = encryptedData.mid(i, 16);
        QByteArray decryptedBlock(16, 0);

        for (int j = 0; j < 16; ++j) {
            quint8 byte = static_cast<quint8>(block[j]);
            byte = ((byte >> 4) | (byte << 4)) & 0xFF;
            byte ^= static_cast<quint8>(key[(j + 7) % key.size()]);
            byte = (byte - j - (i / 16)) & 0xFF;
            byte ^= static_cast<quint8>(key[j % key.size()]);
            byte ^= static_cast<quint8>(iv[j % iv.size()]);
            decryptedBlock[j] = static_cast<char>(byte);
        }
        decrypted.append(decryptedBlock);
    }

    return pkcs7Unpad(decrypted);
}

QString EncryptionHandler::encryptData(const QJsonObject& data)
{
    try {
        QJsonObject enhancedData = data;

        // Timestamp compatibility for Qt 5.6.3
#if QT_VERSION >= QT_VERSION_CHECK(5, 8, 0)
        enhancedData["timestamp"] = static_cast<qint64>(QDateTime::currentSecsSinceEpoch());
#else
        enhancedData["timestamp"] = static_cast<qint64>(QDateTime::currentDateTime().toMSecsSinceEpoch() / 1000);
#endif

#if QT_VERSION >= QT_VERSION_CHECK(5, 10, 0)
        // Modern Qt
        quint32 nonceValue = QRandomGenerator::global()->generate();
#else
        // Legacy Qt
        static bool seeded = false;
        if (!seeded) {
            qsrand(QTime::currentTime().msec());
            seeded = true;
        }
        quint32 nonceValue = qrand();
#endif
        enhancedData["nonce"] = QString::number(nonceValue);

        QJsonDocument doc(enhancedData);
        QByteArray jsonData = doc.toJson(QJsonDocument::Compact);

        QByteArray iv = generateRandomIV();
        QByteArray encrypted = encryptAES(jsonData, encryptionKey_, iv);

        QByteArray result = iv + encrypted;
        return bytesToHex(result);

    } catch (const std::exception& e) {
        qWarning() << "Encryption error:" << e.what();
        throw std::runtime_error("Encryption failed");
    }
}

QJsonObject EncryptionHandler::decryptData(const QString& encryptedHex)
{
    try {
        QByteArray data = hexToBytes(encryptedHex);

        if (data.size() < 16) {
            throw new std::runtime_error("Encrypted data too short");
        }

        QByteArray iv = data.left(16);
        QByteArray encryptedData = data.mid(16);
        QByteArray decrypted = decryptAES(encryptedData, encryptionKey_, iv);

        QJsonDocument doc = QJsonDocument::fromJson(decrypted);
        if (doc.isNull() || !doc.isObject()) {
            throw new std::runtime_error("Invalid JSON after decryption");
        }

        QJsonObject result = doc.object();

        if (result.contains("timestamp")) {
            qint64 timestamp = result["timestamp"].toVariant().toLongLong();

            // Timestamp compatibility for Qt 5.6.3
#if QT_VERSION >= QT_VERSION_CHECK(5, 8, 0)
            qint64 currentTime = QDateTime::currentSecsSinceEpoch();
#else
            qint64 currentTime = QDateTime::currentDateTime().toMSecsSinceEpoch() / 1000;
#endif

            qint64 timeDiff = qAbs(currentTime - timestamp);

            if (timeDiff > 300) {
                throw new std::runtime_error("Request timestamp expired");
            }
        }

        return result;

    } catch (const std::exception& e) {
        qWarning() << "Decryption error:" << e.what();
        throw new std::runtime_error("Decryption failed");
    }
}


QString EncryptionHandler::encryptVersionRequest(const QString& product, int major, int minor, int patch)
{
    QJsonObject requestData;
    requestData["cmd"] = "VERSION";
    requestData["ID"] = product;
    requestData["major"] = major;
    requestData["minor"] = minor;
    requestData["patch"] = patch;

    return encryptData(requestData);
}

QString EncryptionHandler::encryptVersionRequest(int productId, int major, int minor, int patch)
{
    QJsonObject requestData;
    requestData["cmd"] = "VERSION";
    requestData["ID"] = QString::number(productId);
    requestData["major"] = major;
    requestData["minor"] = minor;
    requestData["patch"] = patch;

    return encryptData(requestData);
}

QJsonObject EncryptionHandler::decryptVersionResponse(const QString& encryptedHex)
{
    return decryptData(encryptedHex);
}

bool EncryptionHandler::isValidEncryptedData(const QString& encryptedHex)
{
    try {
        decryptData(encryptedHex);
        return true;
    } catch (...) {
        return false;
    }
}

QByteArray EncryptionHandler::hexToBytes(const QString& hex)
{
    return QByteArray::fromHex(hex.toUtf8());
}

QString EncryptionHandler::bytesToHex(const QByteArray& bytes)
{
    return QString(bytes.toHex());
}


} // namespace UTIL

