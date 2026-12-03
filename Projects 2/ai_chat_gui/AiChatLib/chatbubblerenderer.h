#ifndef CHATBUBBLERENDERER_H
#define CHATBUBBLERENDERER_H

#include <QString>
#include <QList>
#include "aichatlib_global.h"

namespace AiChat {

// A single displayed message
struct AICHATLIB_EXPORT ChatMessage {
    QString sender;
    QString text;
    bool    isUser;
    bool    isSystem;

    ChatMessage()
        : sender(), text(), isUser(false), isSystem(false)
    {}
};

// Theme colors used by the renderer
struct AICHATLIB_EXPORT ChatTheme {
    QString bgColorUser;
    QString bgColorAI;
    QString borderColorUser;
    QString borderColorAI;
    QString senderColorUser;
    QString senderColorAI;
    QString textColorUser;
    QString textColorAI;
    QString systemColor;

    static ChatTheme dark();
    static ChatTheme light();
};

class AICHATLIB_EXPORT ChatBubbleRenderer
{
public:
    // Builds the full HTML for a chat transcript
    static QString render(const QList<ChatMessage> &messages,
                          const ChatTheme &theme,
                          bool isDarkMode);
};

} // namespace AiChat

#endif // CHATBUBBLERENDERER_H
