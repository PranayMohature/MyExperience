#include <QFontMetrics>
#include <QPainter>
#include <QRegularExpression>
#include "searchresultdelegate.h"

SearchResultDelegate::SearchResultDelegate(QObject *parent)
    : QStyledItemDelegate(parent)
{
}

void SearchResultDelegate::paint(
    QPainter *painter,
    const QStyleOptionViewItem &option,
    const QModelIndex &index) const
{
    if (option.state & QStyle::State_Selected) {
        painter->fillRect(option.rect,option.palette.highlight());
    }

    QString displayText =index.data(Qt::DisplayRole).toString();

    if (displayText.contains("<b>") &&
        displayText.contains("</b>"))
    {
        const auto boldBegin =displayText.indexOf("<b>") + 3;
        const auto boldEnd =displayText.indexOf("</b>", boldBegin);

        if (boldBegin >= 3 &&
            boldEnd > boldBegin)
        {
            const QString boldText =displayText.mid(boldBegin,boldEnd - boldBegin);

            QString plainText =displayText;
            plainText.remove("<b>").remove("</b>");

            QFont defaultFont =painter->font();
            QFontMetrics fm(defaultFont);

            QString prefix =plainText.left(boldBegin - 3);
            QString suffix =plainText.mid(boldEnd - 3);
            painter->setPen(option.state &QStyle::State_Selected
                    ? option.palette.highlightedText().color()
                    : option.palette.text().color());
            painter->drawText(option.rect.x(),option.rect.y() + fm.ascent(),prefix);

            QFont boldFont =defaultFont;
            boldFont.setBold(true);

            QFontMetrics boldFm(boldFont);
            painter->setFont(boldFont);
            painter->setPen(Qt::blue);

            int prefixWidth =fm.horizontalAdvance(prefix);
            painter->drawText(option.rect.x() +prefixWidth,option.rect.y() +fm.ascent(),boldText);
            painter->setFont(defaultFont);
            painter->setPen(option.state &QStyle::State_Selected? option.palette.highlightedText().color(): option.palette.text().color());

            int boldWidth =boldFm.horizontalAdvance(boldText);
            painter->drawText(option.rect.x() +prefixWidth +boldWidth,option.rect.y() +fm.ascent(),suffix);
            painter->setFont(defaultFont);

            return;
        }
    }

    QStyledItemDelegate::paint(painter,option,index);
}

QSize SearchResultDelegate::sizeHint(const QStyleOptionViewItem &option,
                                     const QModelIndex &index) const
{
    Q_UNUSED(option);
    Q_UNUSED(index);
    return QSize(100, 24);
}
