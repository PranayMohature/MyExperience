#include "aichatfactory.h"
#include "chatwidget.h"

namespace AiChat {

QWidget *CreateChatAIWidget(QWidget *parent, AppSettings *settings)
{
    return new ChatWidget(settings, parent);
}

} // namespace AiChat
