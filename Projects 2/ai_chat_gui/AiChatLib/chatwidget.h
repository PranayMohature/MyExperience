#ifndef CHATWIDGET_H
#define CHATWIDGET_H

#include <QWidget>
#include <QList>
#include <QColor>
#include <QVariantAnimation>

#include "aichatlib_global.h"
#include "chattypes.h"
#include "chatbubblerenderer.h"

class QTextBrowser;
class QTextEdit;
class QPushButton;
class QLabel;
class QTimer;
class QGraphicsOpacityEffect;
class QPropertyAnimation;

namespace AiChat {

class AppSettings;
class ChatApiClient;
class SettingsDialog;

class AICHATLIB_EXPORT ChatWidget : public QWidget
{
    Q_OBJECT

public:
    // If settings == nullptr, the widget creates its own AppSettings
    // and a fresh ChatApiClient.
    explicit ChatWidget(AppSettings *settings = nullptr, QWidget *parent = nullptr);
    ~ChatWidget();

    // ---- Accessors (for advanced embedding) ----
    AppSettings   *settings() const;
    ChatApiClient *client()   const;

    // ---- Convenience API ----
    void sendMessage(const QString &text);
    void newConversation();
    void clearHistory();

    // ---- Developer mode ----
    // Shows / hides the settings button. Also toggled by Ctrl+Shift+Alt+S.
    void setDeveloperMode(bool enabled);
    bool isDeveloperMode() const;

signals:
    void messageSent(const QString &text);
    void replyReceived(const AiChat::ChatReply &reply);
    void connectionStatusChanged(AiChat::ConnectionStatus status);

protected:
    bool eventFilter(QObject *obj, QEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;

private slots:
    void onSendMessage();
    void onNewChat();
    void onClearChat();
    void toggleTheme();
    void onMessageTextChanged();
    void onOpenSettings();
    void onUnlockTriggered();

    // From ChatApiClient
    void onRequestStarted();
    void onRequestFinished();
    void onReplyReceived(const AiChat::ChatReply &reply);
    void onWarning(const QString &message);
    void onError(const QString &message);
    void onStatusChanged(AiChat::ConnectionStatus status);

private:
    // Setup
    void buildUi();
    void setupConnections();
    void installShortcuts();

    // Rendering
    void addMessage(const QString &sender, const QString &text, bool isUser);
    void rebuildChatDisplay();
    void removeThinkingMessage();
    void scrollToBottom();

    // Theme
    void applyTheme(bool darkMode);

    // UI state
    void setUIEnabled(bool enabled);
    void updateStatusLabel(ConnectionStatus status);

    // Interactive nodes
    void handleInteractive(const QJsonObject &interactive);

    // Transient toast
    void showToast(const QString &message);

    // Members — no `ui` pointer, built in code
    AppSettings   *m_settings;
    ChatApiClient *m_api;
    SettingsDialog *m_settingsDialog;
    bool           m_ownsSettings;   // true if we created m_settings

    // Widgets
    QPushButton *newChatButton;
    QPushButton *clearButton;
    QPushButton *themeButton;
    QPushButton *settingsButton;
    QLabel      *statusLabel;
    QTextBrowser *chatDisplay;
    QTextEdit   *messageInput;
    QPushButton *sendButton;

    // Toast
    QLabel                 *toastLabel;
    QGraphicsOpacityEffect *toastOpacity;
    QPropertyAnimation     *toastFade;
    QTimer                 *toastTimer;

    // Send button animation
    QVariantAnimation *sendButtonAnim;
    QColor             currentSendButtonColor;

    // State
    QList<ChatMessage> messageHistory;
    bool               isDarkMode;
    bool               isProcessing;
    bool               developerMode;
};

} // namespace AiChat

#endif // CHATWIDGET_H
