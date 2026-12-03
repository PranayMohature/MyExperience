#ifndef AICHATFACTORY_H
#define AICHATFACTORY_H

#include <QWidget>
#include "aichatlib_global.h"

namespace AiChat {

class AppSettings;

// Creates a fully functional, self-contained AI chat widget.
//
// Usage (standalone):
//   QWidget *w = AiChat::CreateChatAIWidget();
//
// Usage (embedded — reuse an existing settings object):
//   AppSettings *s = ...;  // e.g. loaded from your own config
//   QWidget *w = AiChat::CreateChatAIWidget(parent, s);
//

AICHATLIB_EXPORT QWidget *CreateChatAIWidget(
        QWidget *parent       = nullptr,
        AppSettings *settings = nullptr);

} // namespace AiChat

#endif // AICHATFACTORY_H
