#ifndef CHATAPICLIENT_H
#define CHATAPICLIENT_H

#include <QObject>
#include <QJsonObject>
#include <QJsonArray>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QTimer>
#include <QString>

#include "aichatlib_global.h"
#include "chattypes.h"

namespace AiChat {

class AppSettings;

class AICHATLIB_EXPORT ChatApiClient : public QObject
{
    Q_OBJECT

public:
    explicit ChatApiClient(AppSettings *settings, QObject *parent = nullptr);
    ~ChatApiClient();

    // ---------- Configuration ----------
    // Re-read the settings on the next call to any send method.
    void reloadConfig();

    // ---------- Conversation control ----------
    void    startNewConversation();
    QString chatId() const;

    // ---------- Chat ----------
    void sendMessage(const QString &message);
    void sendSelection(const QString &key, const QString &value);
    void sendFormData(const QJsonObject &formData);

    // ---------- Status ----------
    void startStatusMonitoring();
    void stopStatusMonitoring();
    void checkStatusNow();

    // ---------- State ----------
    bool             isOnline() const;
    bool             isBusy()   const;
    ConnectionStatus status()   const;

signals:
    // Emitted as soon as a request has been fired (show "Thinking…")
    void requestStarted();

    // Emitted when a request finishes (success, error, or cancellation)
    void requestFinished();

    // A successful reply from the AI. May be plain text or interactive.
    void replyReceived(const AiChat::ChatReply &reply);

    // Non-fatal problem (empty choices, unexpected schema, etc.)
    void warningOccurred(const QString &message);

    // Hard failure (network, auth, server error)
    void errorOccurred(const QString &message);

    // Connection status to the backend changed
    void statusChanged(AiChat::ConnectionStatus status);

private slots:
    void onChatReplyFinished(QNetworkReply *reply);
    void onStatusReplyFinished(QNetworkReply *reply);

private:
    QNetworkRequest buildChatRequest() const;
    QNetworkRequest buildStatusRequest() const;
    QJsonObject     buildChatBody(const QString &userContent) const;
    QJsonObject     buildInteractiveBody(const QString &content) const;

    void    setStatus(ConnectionStatus s);
    QString generateChatId() const;

    void    handleSuccessReply(const QJsonObject &response);
    void    handleInteractive(const QJsonObject &interactive);

    AppSettings           *m_settings;
    QNetworkAccessManager *m_nam;
    QTimer                *m_statusTimer;
    QString                m_chatId;
    ConnectionStatus       m_status;
    bool                   m_busy;
};

} // namespace AiChat

#endif // CHATAPICLIENT_H
