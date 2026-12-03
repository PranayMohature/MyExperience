#include "chatbubblerenderer.h"

namespace AiChat {

ChatTheme ChatTheme::dark()
{
    ChatTheme c;
    c.bgColorUser     = "#1e2a3a";
    c.borderColorUser = "#2196f3";
    c.senderColorUser = "#4fc3f7";
    c.textColorUser   = "#ffffff";

    c.bgColorAI       = "#203020";
    c.borderColorAI   = "#4caf50";
    c.senderColorAI   = "#81c784";
    c.textColorAI     = "#ffffff";

    c.systemColor     = "#ffb74d";
    return c;
}

ChatTheme ChatTheme::light()
{
    ChatTheme c;
    c.bgColorUser     = "#e3f2fd";
    c.borderColorUser = "#90caf9";
    c.senderColorUser = "#1976d2";
    c.textColorUser   = "#000000";

    c.bgColorAI       = "#e6f7d5";
    c.borderColorAI   = "#89e54f";
    c.senderColorAI   = "#2e7d32";
    c.textColorAI     = "#000000";

    c.systemColor     = "#e65100";
    return c;
}

QString ChatBubbleRenderer::render(const QList<ChatMessage> &messages,
                                   const ChatTheme &theme,
                                   bool isDarkMode)
{
    const QString rootBg = isDarkMode ? "#1e1e1e" : "#ffffff";

    QString html;
    html += "<html><body style='margin:0; padding:0; background-color:"
          + rootBg + ";'>";
    html += "<table width='100%' cellspacing='0' cellpadding='0' border='0'>";

    for (int i = 0; i < messages.size(); ++i) {
        const ChatMessage &msg = messages[i];

        QString align, bgColor, borderColor, senderColor, textColor;

        if (msg.isSystem) {
            align       = "center";
            bgColor     = isDarkMode ? "#2d1b00" : "#fff3e0";
            borderColor = isDarkMode ? "#4a2a00" : "#ffe0b2";
            senderColor = theme.systemColor;
            textColor   = isDarkMode ? "#ffffff" : "#000000";
        } else if (msg.isUser) {
            align       = "right";
            bgColor     = theme.bgColorUser;
            borderColor = theme.borderColorUser;
            senderColor = theme.senderColorUser;
            textColor   = theme.textColorUser;
        } else {
            align       = "left";
            bgColor     = isDarkMode ? "#203020"
                                     : "rgba(137, 229, 79, 0.25)";
            borderColor = theme.borderColorAI;
            senderColor = theme.senderColorAI;
            textColor   = theme.textColorAI;
        }

        QString safeText = msg.text.toHtmlEscaped();
        safeText.replace("\n", "<br>");

        html += "<tr><td style='padding:6px 10px;' align='" + align + "'>";
        html += QString(
            "<table cellspacing='0' cellpadding='10' border='0' "
            "       style='background-color:%1; border:2px solid %2;'>"
            "  <tr><td style='background-color:%1;'>"
            "    <div style='color:%3; font-size:12px; font-weight:bold;'>%4</div>"
            "    <div style='color:%5; font-size:13px;'>%6</div>"
            "  </td></tr>"
            "</table>"
        ).arg(bgColor, borderColor, senderColor,
              msg.sender.toHtmlEscaped(), textColor, safeText);
        html += "</td></tr>";
        html += "<tr><td height='4'></td></tr>";
    }

    html += "</table></body></html>";
    return html;
}

} // namespace AiChat
