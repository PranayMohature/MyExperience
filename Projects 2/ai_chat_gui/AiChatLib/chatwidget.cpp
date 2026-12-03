#include "chatwidget.h"
#include "appsettings.h"
#include "chatapiclient.h"
#include "settingsdialog.h"

#include <QTextBrowser>
#include <QTextEdit>
#include <QStyle>
#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QScrollArea>
#include <QTimer>
#include <QShortcut>
#include <QKeyEvent>
#include <QMouseEvent>
#include <QResizeEvent>
#include <QTextCursor>
#include <QInputDialog>
#include <QDialog>
#include <QDialogButtonBox>
#include <QFormLayout>
#include <QLineEdit>
#include <QDoubleValidator>
#include <QMap>
#include <QGraphicsOpacityEffect>
#include <QPropertyAnimation>
#include <QApplication>
#include <QPalette>
#include <QMessageBox>

namespace AiChat {

// ==================================================================
//  Construction
// ==================================================================
ChatWidget::ChatWidget(AppSettings *settings, QWidget *parent)
    : QWidget(parent)
    , m_settings(settings)
    , m_api(nullptr)
    , m_settingsDialog(nullptr)
    , m_ownsSettings(false)
    , newChatButton(nullptr)
    , clearButton(nullptr)
    , themeButton(nullptr)
    , settingsButton(nullptr)
    , statusLabel(nullptr)
    , chatDisplay(nullptr)
    , messageInput(nullptr)
    , sendButton(nullptr)
    , toastLabel(nullptr)
    , toastOpacity(nullptr)
    , toastFade(nullptr)
    , toastTimer(nullptr)
    , sendButtonAnim(nullptr)
    , currentSendButtonColor(QColor("#3a3a3a"))
    , isDarkMode(false)
    , isProcessing(false)
    , developerMode(false)
{
    // Own a settings object if the caller didn't provide one
    if (!m_settings) {
        m_settings = new AppSettings(this);
        m_ownsSettings = true;
    }

    m_api = new ChatApiClient(m_settings, this);
    isDarkMode = m_settings->darkMode();

    buildUi();
    setupConnections();
    installShortcuts();

    applyTheme(isDarkMode);
    themeButton->setText(isDarkMode ? QString::fromUtf8("🌙 Dark")
                                    : QString::fromUtf8("☀️ Light"));

    // Welcome
    addMessage("AI Assistant",
               "Hello! I'm your AI assistant. How can I help you today?",
               false);

    // Kick off status monitoring
    m_api->startStatusMonitoring();

    // Hide developer features until unlocked
    setDeveloperMode(false);
}

ChatWidget::~ChatWidget()
{
}

// ==================================================================
//  Accessors
// ==================================================================
AppSettings   *ChatWidget::settings() const { return m_settings; }
ChatApiClient *ChatWidget::client()   const { return m_api; }

// ==================================================================
//  UI construction (all in code — no .ui file)
// ==================================================================
void ChatWidget::buildUi()
{
    // ---- Toolbar ----
    newChatButton = new QPushButton(tr("New Chat"), this);
    clearButton   = new QPushButton(tr("Clear"),    this);
    themeButton   = new QPushButton(QString::fromUtf8("🌙 Dark"), this);
    settingsButton= new QPushButton(QString::fromUtf8("⚙️ Settings"), this);
    statusLabel   = new QLabel(QString::fromUtf8("🟡 Connecting..."), this);
    statusLabel->setAlignment(Qt::AlignRight | Qt::AlignVCenter);

    QHBoxLayout *toolbar = new QHBoxLayout;
    toolbar->setContentsMargins(8, 8, 8, 8);
    toolbar->setSpacing(6);
    toolbar->addWidget(newChatButton);
    toolbar->addWidget(clearButton);
    toolbar->addWidget(themeButton);
    toolbar->addWidget(settingsButton);
    toolbar->addStretch();
    toolbar->addWidget(statusLabel);

    // ---- Chat display ----
    chatDisplay = new QTextBrowser(this);
    chatDisplay->setReadOnly(true);
    chatDisplay->setOpenExternalLinks(false);
    chatDisplay->setOpenLinks(false);
    chatDisplay->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

    // ---- Input area ----
    messageInput = new QTextEdit(this);
    messageInput->setPlaceholderText(
        tr("Type your message here... (Enter to send, Shift+Enter for newline)"));
    messageInput->setMaximumHeight(100);
    messageInput->installEventFilter(this);

    sendButton = new QPushButton(tr("Send"), this);
    sendButton->setEnabled(false);
    sendButton->setMinimumWidth(80);
    sendButton->setMaximumWidth(100);

    QHBoxLayout *inputRow = new QHBoxLayout;
    inputRow->setContentsMargins(8, 4, 8, 8);
    inputRow->setSpacing(6);
    inputRow->addWidget(messageInput, 1);
    inputRow->addWidget(sendButton, 0);

    // ---- Root layout ----
    QVBoxLayout *root = new QVBoxLayout(this);
    root->setContentsMargins(0, 0, 0, 0);
    root->setSpacing(4);
    root->addLayout(toolbar);
    root->addWidget(chatDisplay, 1);
    root->addLayout(inputRow);

    // ---- Toast ----
    toastLabel = new QLabel(this);
    toastLabel->setAlignment(Qt::AlignCenter);
    toastLabel->setAttribute(Qt::WA_TransparentForMouseEvents, true);
    toastLabel->setVisible(false);
    toastLabel->setStyleSheet(
        "QLabel {"
        "  background-color: rgba(40, 40, 40, 220);"
        "  color: #ffffff;"
        "  border: 1px solid #4a4a4a;"
        "  border-radius: 8px;"
        "  padding: 10px 18px;"
        "  font-size: 13px;"
        "  font-weight: bold;"
        "}"
    );

    toastOpacity = new QGraphicsOpacityEffect(toastLabel);
    toastOpacity->setOpacity(0.0);
    toastLabel->setGraphicsEffect(toastOpacity);

    toastFade = new QPropertyAnimation(toastOpacity, "opacity", this);
    toastFade->setDuration(300);
    toastFade->setEasingCurve(QEasingCurve::InOutQuad);

    toastTimer = new QTimer(this);
    toastTimer->setSingleShot(true);
    toastTimer->setInterval(2000);
    connect(toastTimer, &QTimer::timeout, this, [this]() {
        toastFade->stop();
        toastFade->setStartValue(1.0);
        toastFade->setEndValue(0.0);
        toastFade->start();
    });
    connect(toastFade, &QPropertyAnimation::finished, this, [this]() {
        if (toastOpacity->opacity() < 0.01) {
            toastLabel->setVisible(false);
        }
    });

    // ---- Send button animation ----
    sendButtonAnim = new QVariantAnimation(this);
    sendButtonAnim->setDuration(220);
    sendButtonAnim->setEasingCurve(QEasingCurve::OutCubic);
    connect(sendButtonAnim, &QVariantAnimation::valueChanged,
            this, [this](const QVariant &value) {
        QColor c = value.value<QColor>();
        sendButton->setStyleSheet(QString(
            "QPushButton {"
            "  background-color: %1;"
            "  color: #ffffff;"
            "  border: 1px solid %2;"
            "  border-radius: 4px;"
            "  padding: 6px 12px;"
            "  font-weight: bold;"
            "}"
        ).arg(c.name(), c.darker(120).name()));
    });
}

// ==================================================================
//  Connections & shortcuts
// ==================================================================
void ChatWidget::setupConnections()
{
    connect(sendButton,    &QPushButton::clicked, this, &ChatWidget::onSendMessage);
    connect(newChatButton, &QPushButton::clicked, this, &ChatWidget::onNewChat);
    connect(clearButton,   &QPushButton::clicked, this, &ChatWidget::onClearChat);
    connect(themeButton,   &QPushButton::clicked, this, &ChatWidget::toggleTheme);
    connect(settingsButton,&QPushButton::clicked, this, &ChatWidget::onOpenSettings);
    connect(messageInput, &QTextEdit::textChanged, this, &ChatWidget::onMessageTextChanged);

    connect(m_api, &ChatApiClient::requestStarted,  this, &ChatWidget::onRequestStarted);
    connect(m_api, &ChatApiClient::requestFinished, this, &ChatWidget::onRequestFinished);
    connect(m_api, &ChatApiClient::replyReceived,   this, &ChatWidget::onReplyReceived);
    connect(m_api, &ChatApiClient::warningOccurred, this, &ChatWidget::onWarning);
    connect(m_api, &ChatApiClient::errorOccurred,   this, &ChatWidget::onError);
    connect(m_api, &ChatApiClient::statusChanged,   this, &ChatWidget::onStatusChanged);

    // Keep theme in sync with settings changes
    connect(m_settings, &AppSettings::settingsChanged, this, [this]() {
        if (isDarkMode != m_settings->darkMode()) {
            isDarkMode = m_settings->darkMode();
            applyTheme(isDarkMode);
            themeButton->setText(isDarkMode ? QString::fromUtf8("🌙 Dark")
                                            : QString::fromUtf8("☀️ Light"));
        }
    });
}

void ChatWidget::installShortcuts()
{
    // Developer unlock: Ctrl+Shift+Alt+S
    QShortcut *devShortcut = new QShortcut(
        QKeySequence(Qt::CTRL + Qt::SHIFT + Qt::ALT + Qt::Key_S), this);
    connect(devShortcut, &QShortcut::activated,
            this, &ChatWidget::onUnlockTriggered);
}

// ==================================================================
//  Developer mode
// ==================================================================
void ChatWidget::setDeveloperMode(bool enabled)
{
    developerMode = enabled;
    settingsButton->setVisible(enabled);
}

bool ChatWidget::isDeveloperMode() const
{
    return developerMode;
}

void ChatWidget::onUnlockTriggered()
{
    if (developerMode) {
        setDeveloperMode(false);
        showToast(QString::fromUtf8("🔒 Developer settings hidden"));
    } else {
        setDeveloperMode(true);
        showToast(QString::fromUtf8("🔓 Developer settings unlocked"));
    }
}

// ==================================================================
//  Event filter
// ==================================================================
bool ChatWidget::eventFilter(QObject *obj, QEvent *event)
{
    if (obj == messageInput && event->type() == QEvent::KeyPress) {
        QKeyEvent *keyEvent = static_cast<QKeyEvent*>(event);
        if (keyEvent->key() == Qt::Key_Return
            || keyEvent->key() == Qt::Key_Enter) {
            if (keyEvent->modifiers() & Qt::ShiftModifier)
                return false;
            onSendMessage();
            return true;
        }
    }
    return QWidget::eventFilter(obj, event);
}

void ChatWidget::resizeEvent(QResizeEvent *event)
{
    QWidget::resizeEvent(event);
    if (toastLabel && toastLabel->isVisible()) {
        // Reposition toast
        QPoint chatTopLeft = chatDisplay->mapTo(this, QPoint(0, 0));
        QSize  chatSize    = chatDisplay->size();
        int x = chatTopLeft.x() + (chatSize.width() - toastLabel->width()) / 2;
        int y = chatTopLeft.y() + chatSize.height() - toastLabel->height() - 30;
        toastLabel->move(qMax(0, x), qMax(0, y));
    }
}

// ==================================================================
//  Toast
// ==================================================================
void ChatWidget::showToast(const QString &message)
{
    toastLabel->setText(message);
    toastLabel->adjustSize();
    toastLabel->raise();

    QPoint chatTopLeft = chatDisplay->mapTo(this, QPoint(0, 0));
    QSize  chatSize    = chatDisplay->size();

    int x = chatTopLeft.x() + (chatSize.width() - toastLabel->width()) / 2;
    int y = chatTopLeft.y() + chatSize.height() - toastLabel->height() - 30;

    toastLabel->move(qMax(0, x), qMax(0, y));
    toastLabel->setVisible(true);
    toastLabel->raise();

    toastOpacity->setOpacity(1.0);
    toastTimer->start();
}

// ==================================================================
//  Chat rendering
// ==================================================================
void ChatWidget::scrollToBottom()
{
    QTextCursor cursor = chatDisplay->textCursor();
    cursor.movePosition(QTextCursor::End);
    chatDisplay->setTextCursor(cursor);
}

void ChatWidget::addMessage(const QString &sender,
                            const QString &text,
                            bool isUser)
{
    ChatMessage msg;
    msg.sender   = sender;
    msg.text     = text;
    msg.isUser   = isUser;
    msg.isSystem = (sender == "System");
    messageHistory.append(msg);
    rebuildChatDisplay();
}

void ChatWidget::removeThinkingMessage()
{
    for (int i = messageHistory.size() - 1; i >= 0; --i) {
        if (messageHistory[i].text.contains(QString::fromUtf8("⏳ Thinking..."))
         || messageHistory[i].text.contains(QString::fromUtf8("⏳ Processing"))) {
            messageHistory.removeAt(i);
        }
    }
}

void ChatWidget::rebuildChatDisplay()
{
    ChatTheme theme = isDarkMode ? ChatTheme::dark() : ChatTheme::light();
    chatDisplay->setHtml(ChatBubbleRenderer::render(messageHistory,
                                                    theme,
                                                    isDarkMode));
    scrollToBottom();
}

// ==================================================================
//  Sending / receiving
// ==================================================================
void ChatWidget::onSendMessage()
{
    QString message = messageInput->toPlainText().trimmed();
    if (message.isEmpty() || isProcessing) return;
    if (!m_api->isOnline()) return;

    addMessage("You", message, true);
    messageInput->clear();

    emit messageSent(message);
    m_api->sendMessage(message);
}

void ChatWidget::sendMessage(const QString &text)
{
    if (text.trimmed().isEmpty()) return;
    messageInput->setPlainText(text);
    onSendMessage();
}

void ChatWidget::onRequestStarted()
{
    isProcessing = true;
    setUIEnabled(false);
    addMessage("AI Assistant", QString::fromUtf8("⏳ Thinking..."), false);
}

void ChatWidget::onRequestFinished()
{
    isProcessing = false;
    setUIEnabled(true);
}

void ChatWidget::onReplyReceived(const ChatReply &reply)
{
    removeThinkingMessage();

    if (reply.isInteractive) {
        handleInteractive(reply.interactive);
        emit replyReceived(reply);
        return;
    }

    if (!reply.text.isEmpty()) {
        addMessage(reply.sender, reply.text, false);
    }
    emit replyReceived(reply);
}

void ChatWidget::onWarning(const QString &message)
{
    removeThinkingMessage();
    addMessage("System", QString::fromUtf8("⚠️ ") + message, false);
}

void ChatWidget::onError(const QString &message)
{
    removeThinkingMessage();
    addMessage("System", QString::fromUtf8("⚠️ ") + message, false);
}

void ChatWidget::onStatusChanged(ConnectionStatus status)
{
    updateStatusLabel(status);
    setUIEnabled(status == ConnectionStatus::Online);
    emit connectionStatusChanged(status);
}

// ==================================================================
//  Interactive nodes
// ==================================================================
void ChatWidget::handleInteractive(const QJsonObject &interactive)
{
    QString type = interactive["type"].toString();
    QJsonObject params = interactive["params"].toObject();
    QString description = params["description"].toString();

    if (type == "userSelect") {
        QJsonArray options = params["userSelectOptions"].toArray();
        QStringList items;
        QMap<QString, QString> keyMap;

        for (int i = 0; i < options.size(); ++i) {
            QJsonObject opt = options[i].toObject();
            QString value = opt["value"].toString();
            QString key   = opt["key"].toString();
            items << value;
            keyMap[value] = key;
        }

        bool ok = false;
        QString selected = QInputDialog::getItem(
            this, "User Selection",
            description.isEmpty() ? "Choose an option:" : description,
            items, 0, false, &ok);

        if (ok && !selected.isEmpty()) {
            addMessage("You", selected, true);
            m_api->sendSelection(keyMap[selected], selected);
        }
    }
    else if (type == "userInput") {
        QJsonArray formFields = params["inputForm"].toArray();
        QDialog dialog(this);
        dialog.setWindowTitle("Form Input");
        QFormLayout *layout = new QFormLayout(&dialog);

        QMap<QString, QLineEdit*> fieldMap;

        for (int i = 0; i < formFields.size(); ++i) {
            QJsonObject field = formFields[i].toObject();
            QString key       = field["key"].toString();
            QString label     = field["label"].toString();
            QString fieldType = field["type"].toString();

            QLineEdit *edit = new QLineEdit(&dialog);
            if (field.contains("defaultValue"))
                edit->setText(field["defaultValue"].toString());
            if (fieldType == "numberInput")
                edit->setValidator(new QDoubleValidator(edit));

            layout->addRow(label + ":", edit);
            fieldMap[key] = edit;
        }

        QDialogButtonBox *buttons = new QDialogButtonBox(
            QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dialog);
        connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
        connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);
        layout->addRow(buttons);

        if (dialog.exec() == QDialog::Accepted) {
            QJsonObject formData;
            QString displayText;
            QMapIterator<QString, QLineEdit*> it(fieldMap);
            while (it.hasNext()) {
                it.next();
                formData[it.key()] = it.value()->text();
                displayText += it.key() + ": " + it.value()->text() + "\n";
            }
            addMessage("You", displayText.trimmed(), true);
            m_api->sendFormData(formData);
        }
    }
}

// ==================================================================
//  UI state
// ==================================================================
void ChatWidget::updateStatusLabel(ConnectionStatus status)
{
    QString text, style;
    switch (status) {
    case ConnectionStatus::Connecting:
        text  = QString::fromUtf8("🟡 Connecting...");
        style = "QLabel { color: #ffaa00; font-weight: bold; }";
        break;
    case ConnectionStatus::Online:
        text  = QString::fromUtf8("🟢 Online");
        style = "QLabel { color: #00cc00; font-weight: bold; }";
        break;
    case ConnectionStatus::Offline:
    default:
        text  = QString::fromUtf8("🔴 Offline");
        style = "QLabel { color: #ff3333; font-weight: bold; }";
        break;
    }
    statusLabel->setText(text);
    statusLabel->setStyleSheet(style);
}

void ChatWidget::setUIEnabled(bool enabled)
{
    messageInput->setEnabled(enabled);
    onMessageTextChanged();
}

void ChatWidget::onMessageTextChanged()
{
    bool hasText = !messageInput->toPlainText().trimmed().isEmpty();
    bool canSend = hasText && !isProcessing && m_api->isOnline()
                   && messageInput->isEnabled();

    sendButton->setEnabled(canSend);

    QColor targetColor = canSend ? QColor("#22c55e") : QColor("#3a3a3a");
    sendButtonAnim->stop();
    sendButtonAnim->setStartValue(currentSendButtonColor);
    sendButtonAnim->setEndValue(targetColor);
    sendButtonAnim->start();
    currentSendButtonColor = targetColor;
}

// ==================================================================
//  Actions
// ==================================================================
void ChatWidget::onNewChat()
{
    newConversation();
}

void ChatWidget::newConversation()
{
    m_api->startNewConversation();
    messageHistory.clear();
    rebuildChatDisplay();
    addMessage("AI Assistant",
               QString::fromUtf8("🆕 New conversation started! How can I help you?"),
               false);
}

void ChatWidget::onClearChat()
{
    QMessageBox::StandardButton r = QMessageBox::question(
        this, tr("Clear Chat"),
        tr("Are you sure you want to clear all messages?"),
        QMessageBox::Yes | QMessageBox::No);

    if (r == QMessageBox::Yes) {
        clearHistory();
    }
}

void ChatWidget::clearHistory()
{
    messageHistory.clear();
    rebuildChatDisplay();
    addMessage("AI Assistant",
               QString::fromUtf8("Chat cleared. How can I help you?"),
               false);
}

void ChatWidget::onOpenSettings()
{
    if (!m_settingsDialog)
        m_settingsDialog = new SettingsDialog(m_settings, this);

    if (m_settingsDialog->exec() == QDialog::Accepted) {
        m_api->reloadConfig();
        showToast(QString::fromUtf8("✅ Settings saved"));
    }
}

// ==================================================================
//  Theme
// ==================================================================
void ChatWidget::toggleTheme()
{
    isDarkMode = !isDarkMode;
    m_settings->setDarkMode(isDarkMode);
    applyTheme(isDarkMode);
    themeButton->setText(isDarkMode ? QString::fromUtf8("🌙 Dark")
                                    : QString::fromUtf8("☀️ Light"));
}

void ChatWidget::applyTheme(bool darkMode)
{
    if (darkMode) {
        QPalette p;
        p.setColor(QPalette::Window,        QColor(53, 53, 53));
        p.setColor(QPalette::WindowText,    Qt::white);
        p.setColor(QPalette::Base,          QColor(25, 25, 25));
        p.setColor(QPalette::Text,          Qt::white);
        p.setColor(QPalette::Button,        QColor(53, 53, 53));
        p.setColor(QPalette::ButtonText,    Qt::white);
        p.setColor(QPalette::Highlight,     QColor(142, 45, 197).lighter());
        p.setColor(QPalette::HighlightedText, Qt::white);
        setPalette(p);

        setStyleSheet(
            "AiChat--ChatWidget { background-color: #353535; } "
            "QTextBrowser { background-color: #1e1e1e; color: #ffffff; border: 1px solid #2a2a2a; border-radius: 5px; } "
            "QTextEdit { background-color: #1e1e1e; color: #ffffff; border: 1px solid #2a2a2a; border-radius: 3px; padding: 5px; } "
            "QPushButton { background-color: #2b2b2b; color: #ffffff; border: 1px solid #3a3a3a; border-radius: 3px; padding: 5px 10px; } "
            "QPushButton:hover { background-color: #3a3a3a; } "
            "QPushButton:pressed { background-color: #4a4a4a; } "
            "QPushButton:disabled { background-color: #1a1a1a; color: #666666; } "
            "QLabel { color: #ffffff; } "
        );
    } else {
        QPalette p = QApplication::style()->standardPalette();
        p.setColor(QPalette::Highlight,       QColor(0, 120, 215));
        p.setColor(QPalette::HighlightedText, Qt::white);
        setPalette(p);

        setStyleSheet(
            "AiChat--ChatWidget { background-color: #f0f0f0; } "
            "QTextBrowser { background-color: #ffffff; color: #000000; border: 1px solid #d0d0d0; border-radius: 5px; } "
            "QTextEdit { background-color: #ffffff; color: #000000; border: 1px solid #d0d0d0; border-radius: 3px; padding: 5px; } "
            "QPushButton { background-color: #f0f0f0; color: #000000; border: 1px solid #d0d0d0; border-radius: 3px; padding: 5px 10px; } "
            "QPushButton:hover { background-color: #e0e0e0; } "
            "QPushButton:pressed { background-color: #d0d0d0; } "
            "QPushButton:disabled { background-color: #f8f8f8; color: #999999; } "
            "QLabel { color: #000000; } "
        );
    }

    rebuildChatDisplay();
}

} // namespace AiChat
