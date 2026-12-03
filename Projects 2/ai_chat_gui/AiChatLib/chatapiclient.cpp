#include "chatapiclient.h"
#include "appsettings.h"

#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QJsonValue>
#include <QUrl>
#include <QUuid>
#include <QDebug>

namespace AiChat {

// ==================================================================
//  Construction / destruction
// ==================================================================
ChatApiClient::ChatApiClient(AppSettings *settings, QObject *parent)
    : QObject(parent)
    , m_settings(settings)
    , m_nam(new QNetworkAccessManager(this))
    , m_statusTimer(new QTimer(this))
    , m_chatId()
    , m_status(ConnectionStatus::Connecting)
    , m_busy(false)
{
    // Register metatypes so queued signals work
    qRegisterMetaType<AiChat::ChatReply>("AiChat::ChatReply");
    qRegisterMetaType<AiChat::ConnectionStatus>("AiChat::ConnectionStatus");

    connect(m_statusTimer, &QTimer::timeout,
            this, &ChatApiClient::checkStatusNow);

    // If the user changes settings, re-arm the timer with the new interval
    if (m_settings) {
        connect(m_settings, &AppSettings::settingsChanged,
                this, [this]() {
            if (m_statusTimer->isActive()) {
                m_statusTimer->start(m_settings->statusIntervalMs());
            }
        });
    }
}

ChatApiClient::~ChatApiClient()
{
}

// ==================================================================
//  Configuration
// ==================================================================
void ChatApiClient::reloadConfig()
{
    // Nothing cached — build* methods read directly from m_settings.
    // Provided for API symmetry / future caching.
}

// ==================================================================
//  Conversation control
// ==================================================================
void ChatApiClient::startNewConversation()
{
    m_chatId = generateChatId();
}

QString ChatApiClient::chatId() const
{
    return m_chatId;
}

QString ChatApiClient::generateChatId() const
{
    QString uuid = QUuid::createUuid().toString();
    uuid.remove(QChar('{'));
    uuid.remove(QChar('}'));
    return uuid;
}

// ==================================================================
//  State
// ==================================================================
bool ChatApiClient::isOnline() const
{
    return m_status == ConnectionStatus::Online;
}

bool ChatApiClient::isBusy() const
{
    return m_busy;
}

ConnectionStatus ChatApiClient::status() const
{
    return m_status;
}

void ChatApiClient::setStatus(ConnectionStatus s)
{
    if (m_status == s) return;
    m_status = s;
    emit statusChanged(m_status);
}

// ==================================================================
//  Chat: build the request
// ==================================================================
QNetworkRequest ChatApiClient::buildChatRequest() const
{
    QNetworkRequest req(QUrl(m_settings->apiUrl()));
    req.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    req.setHeader(QNetworkRequest::UserAgentHeader,   "AI_Chat_Uperlogic/1.0");

    QString auth = "Bearer " + m_settings->apiKey();
    req.setRawHeader("Authorization", auth.toUtf8());
    return req;
}

QNetworkRequest ChatApiClient::buildStatusRequest() const
{
    // Use the host part of the API URL for a lightweight HEAD probe
    QUrl api(m_settings->apiUrl());
    QUrl root;
    root.setScheme(api.scheme());
    root.setHost(api.host());
    root.setPort(api.port());

    QNetworkRequest req(root);
    req.setHeader(QNetworkRequest::UserAgentHeader, "AI_Chat_Uperlogic/1.0");
    return req;
}

QJsonObject ChatApiClient::buildChatBody(const QString &userContent) const
{
    QJsonObject body;
    body["appId"] = m_settings->appId();

    QString cid = m_chatId;
    if (cid.isEmpty()) {
        cid = const_cast<ChatApiClient*>(this)->generateChatId();
        const_cast<ChatApiClient*>(this)->m_chatId = cid;
    }
    body["chatId"] = cid;

    body["stream"] = false;
    body["detail"] = true;

    QJsonArray messages;
    QJsonObject userMsg;
    userMsg["role"]    = "user";
    userMsg["content"] = userContent;
    messages.append(userMsg);
    body["messages"] = messages;

    return body;
}

QJsonObject ChatApiClient::buildInteractiveBody(const QString &content) const
{
    return buildChatBody(content);
}

// ==================================================================
//  Chat: send
// ==================================================================
void ChatApiClient::sendMessage(const QString &message)
{
    if (m_busy) {
        emit warningOccurred("A request is already in flight.");
        return;
    }
    if (!m_settings || !m_settings->isValid()) {
        emit errorOccurred("API settings are incomplete. Please configure "
                           "the token and URL in Settings.");
        return;
    }

    m_busy = true;
    emit requestStarted();

    QNetworkRequest req = buildChatRequest();
    QJsonObject     body = buildChatBody(message);
    QJsonDocument   doc(body);

    QNetworkReply *reply = m_nam->post(req, doc.toJson());
    connect(reply, &QNetworkReply::finished,
            this, [this, reply]() { onChatReplyFinished(reply); });
}

void ChatApiClient::sendSelection(const QString &key, const QString &value)
{
    Q_UNUSED(key);
    if (m_busy) {
        emit warningOccurred("A request is already in flight.");
        return;
    }
    if (!m_settings || !m_settings->isValid()) {
        emit errorOccurred("API settings are incomplete.");
        return;
    }

    m_busy = true;
    emit requestStarted();

    QNetworkRequest req = buildChatRequest();
    QJsonObject     body = buildInteractiveBody(value);
    QJsonDocument   doc(body);

    QNetworkReply *reply = m_nam->post(req, doc.toJson());
    connect(reply, &QNetworkReply::finished,
            this, [this, reply]() { onChatReplyFinished(reply); });
}

void ChatApiClient::sendFormData(const QJsonObject &formData)
{
    if (m_busy) {
        emit warningOccurred("A request is already in flight.");
        return;
    }
    if (!m_settings || !m_settings->isValid()) {
        emit errorOccurred("API settings are incomplete.");
        return;
    }

    QJsonDocument formDoc(formData);
    QString formJson = QString::fromUtf8(formDoc.toJson(QJsonDocument::Compact));

    m_busy = true;
    emit requestStarted();

    QNetworkRequest req = buildChatRequest();
    QJsonObject     body = buildInteractiveBody(formJson);
    QJsonDocument   doc(body);

    QNetworkReply *reply = m_nam->post(req, doc.toJson());
    connect(reply, &QNetworkReply::finished,
            this, [this, reply]() { onChatReplyFinished(reply); });
}

// ==================================================================
//  Chat: reply handling
// ==================================================================
void ChatApiClient::onChatReplyFinished(QNetworkReply *reply)
{
    // Make sure we clear busy and notify UI even on error
    m_busy = false;

    if (reply->error() != QNetworkReply::NoError) {
        QString err = reply->errorString();

        // Try to read the server's JSON error body for a better message
        QByteArray body = reply->readAll();
        if (!body.isEmpty()) {
            QJsonDocument d = QJsonDocument::fromJson(body);
            if (d.isObject() && d.object().contains("error")) {
                QJsonObject eo = d.object()["error"].toObject();
                if (eo.contains("message"))
                    err = eo["message"].toString();
            }
        }

        emit errorOccurred(err);
        emit requestFinished();
        reply->deleteLater();
        return;
    }

    QByteArray     data = reply->readAll();
    QJsonDocument  doc  = QJsonDocument::fromJson(data);
    reply->deleteLater();

    if (!doc.isObject()) {
        emit warningOccurred("Invalid response from server (not JSON).");
        emit requestFinished();
        return;
    }

    handleSuccessReply(doc.object());
    emit requestFinished();
}

void ChatApiClient::handleSuccessReply(const QJsonObject &response)
{
    // Error object?
    if (response.contains("error")) {
        QJsonObject eo = response["error"].toObject();

        // Full debug dump so we can see what FastGPT actually returned
        QJsonDocument dbg(response);
        qDebug() << "[AiChatLib] FastGPT error response:"
                 << dbg.toJson(QJsonDocument::Compact);
        qDebug() << "[AiChatLib] error object:"
                 << QJsonDocument(eo).toJson(QJsonDocument::Compact);

        QString msg = eo.contains("message")
                    ? eo["message"].toString()
                    : QStringLiteral("Unknown server error");

        // If there's a "code" or "type" field, surface it too
        if (eo.contains("code"))
            msg += QString(" (code: %1)").arg(eo["code"].toVariant().toString());
        if (eo.contains("type"))
            msg += QString(" (type: %1)").arg(eo["type"].toString());

        emit errorOccurred(msg);
        return;
    }

    if (!response.contains("choices")) {
        QJsonDocument dbg(response);
        qDebug() << "Unexpected response:" << dbg.toJson(QJsonDocument::Compact);
        emit warningOccurred("Unexpected response format (no choices).");
        return;
    }

    QJsonArray choices = response["choices"].toArray();
    if (choices.isEmpty()) {
        emit warningOccurred("Empty choices array.");
        return;
    }

    // Lazily generate a chatId on the first successful reply if the
    // caller hasn't already started a conversation.
    if (m_chatId.isEmpty()) {
        m_chatId = generateChatId();
    }

    QJsonObject firstChoice = choices[0].toObject();
    QJsonObject messageObj  = firstChoice["message"].toObject();
    QJsonValue  contentVal  = messageObj["content"];

    if (contentVal.isString()) {
        ChatReply r;
        r.sender = "AI Assistant";
        r.text   = contentVal.toString();
        emit replyReceived(r);
    }
    else if (contentVal.isArray()) {
        QJsonArray contentArr = contentVal.toArray();
        for (int i = 0; i < contentArr.size(); ++i) {
            QJsonObject item = contentArr[i].toObject();

            if (item.contains("text")) {
                ChatReply r;
                r.sender = "AI Assistant";
                r.text   = item["text"].toString();
                emit replyReceived(r);
            }
            else if (item.contains("interactive")) {
                handleInteractive(item["interactive"].toObject());
            }
        }
    }
    else {
        emit warningOccurred("Unknown content format in reply.");
    }
}

void ChatApiClient::handleInteractive(const QJsonObject &interactive)
{
    ChatReply r;
    r.sender        = "AI Assistant";
    r.text          = QString();       // no text; payload only
    r.isInteractive = true;
    r.interactive   = interactive;
    emit replyReceived(r);
}

// ==================================================================
//  Status monitoring
// ==================================================================
void ChatApiClient::startStatusMonitoring()
{
    if (!m_settings) return;
    m_statusTimer->start(m_settings->statusIntervalMs());
    checkStatusNow();
}

void ChatApiClient::stopStatusMonitoring()
{
    m_statusTimer->stop();
}

void ChatApiClient::checkStatusNow()
{
    if (!m_settings || !m_settings->isValid()) {
        setStatus(ConnectionStatus::Offline);
        return;
    }

    if (m_status == ConnectionStatus::Offline) {
        setStatus(ConnectionStatus::Connecting);
    }

    QNetworkRequest req = buildStatusRequest();
    QNetworkReply  *reply = m_nam->head(req);
    connect(reply, &QNetworkReply::finished,
            this, [this, reply]() { onStatusReplyFinished(reply); });
}

void ChatApiClient::onStatusReplyFinished(QNetworkReply *reply)
{
    bool online =
        (reply->error() == QNetworkReply::NoError) ||
        (reply->error() == QNetworkReply::ContentNotFoundError); // 404 is fine

    reply->deleteLater();

    setStatus(online ? ConnectionStatus::Online
                     : ConnectionStatus::Offline);
}

} // namespace AiChat
