#ifndef CHATTYPES_H
#define CHATTYPES_H

#include <QString>
#include <QJsonObject>
#include <QMetaType>
#include "aichatlib_global.h"

namespace AiChat {

// Connection status to the AI backend
enum class ConnectionStatus {
    Connecting,
    Online,
    Offline
};

// A single reply from the AI
struct AICHATLIB_EXPORT ChatReply {
    QString     sender;         // e.g. "AI Assistant"
    QString     text;           // answer text (may be empty when interactive)
    bool        isInteractive;  // true if the workflow returned an interactive node
    QJsonObject interactive;    // raw interactive payload when isInteractive == true

    ChatReply()
        : sender("AI Assistant")
        , text()
        , isInteractive(false)
        , interactive()
    {}
};

// Interactive node types (mirrors FastGPT)
enum class InteractiveType {
    None,
    UserSelect,
    UserInput
};

} // namespace AiChat

Q_DECLARE_METATYPE(AiChat::ChatReply)
Q_DECLARE_METATYPE(AiChat::ConnectionStatus)
Q_DECLARE_METATYPE(AiChat::InteractiveType)

#endif // CHATTYPES_H
