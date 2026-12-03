#include <QFontMetrics>
#include <QPainter>
#include <QPdfSearchModel>
#include "mainwindow.h"
#include "searchresultdelegate.h"

SearchResultDelegate::SearchResultDelegate(QObject *parent)
    : QStyledItemDelegate(parent)
{
}

void SearchResultDelegate::paint(QPainter *painter, const QStyleOptionViewItem &option,
                                 const QModelIndex &index) const
{
    if (option.state & QStyle::State_Selected) {
        painter->fillRect(option.rect, option.palette.highlight());
    }

    const QString displayText = index.data().toString();
    const auto boldBegin = displayText.indexOf(u"<b>", 0, Qt::CaseInsensitive) + 3;
    const auto boldEnd = displayText.indexOf(u"</b>", boldBegin, Qt::CaseInsensitive);

    if (boldBegin >= 3 && boldEnd > boldBegin) {
        const QString pageLabel = tr("Page %1: ").arg(index.data(int(QPdfSearchModel::Role::Page)).toInt());
        const QString boldText = displayText.mid(boldBegin, boldEnd - boldBegin);

        QFont defaultFont = painter->font();
        QFontMetrics fm(defaultFont);
        painter->setPen(option.state & QStyle::State_Selected ?
                            option.palette.highlightedText().color() :
                            option.palette.text().color());
        painter->drawText(option.rect.x(), option.rect.y() + fm.ascent(), pageLabel);
        const int pageLabelWidth = fm.horizontalAdvance(pageLabel);
        const int remainingWidth = option.rect.width() - pageLabelWidth;
        QString prefix = displayText.left(boldBegin - 3);
        prefix = fm.elidedText(prefix, Qt::ElideLeft, remainingWidth/3);
        painter->drawText(option.rect.x() + pageLabelWidth,
                          option.rect.y() + fm.ascent(),
                          prefix);

        QFont boldFont = defaultFont;
        boldFont.setBold(true);
        QFontMetrics boldFm(boldFont);

        painter->setFont(boldFont);
        painter->setPen(Qt::blue); // Highlight color for matches

        const int prefixWidth = fm.horizontalAdvance(prefix);
        painter->drawText(option.rect.x() + pageLabelWidth + prefixWidth,
                          option.rect.y() + fm.ascent(),
                          boldText);
        painter->setFont(defaultFont);
        painter->setPen(option.state & QStyle::State_Selected ?
                            option.palette.highlightedText().color() :
                            option.palette.text().color());

        QString suffix = displayText.mid(boldEnd + 4);
        suffix = fm.elidedText(suffix, Qt::ElideRight, remainingWidth/3);

        const int boldWidth = boldFm.horizontalAdvance(boldText);
        painter->drawText(option.rect.x() + pageLabelWidth + prefixWidth + boldWidth,
                          option.rect.y() + fm.ascent(),
                          suffix);

        painter->setFont(defaultFont);
    } else {
        QStyledItemDelegate::paint(painter, option, index);
    }
}

QSize SearchResultDelegate::sizeHint(const QStyleOptionViewItem &option,
                                     const QModelIndex &index) const
{
    Q_UNUSED(option);
    Q_UNUSED(index);
    return QSize(100, 24);
}
