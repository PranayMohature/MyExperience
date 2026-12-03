#ifndef CHAPTERHANDLER_H
#define CHAPTERHANDLER_H

#include <QObject>
#include <QGraphicsView>
#include <poppler-qt6.h>

class ChapterHandler : public QObject
{
    Q_OBJECT
public:
    explicit ChapterHandler(QGraphicsView *pdfView, QObject *parent = nullptr);
    void setDocument(Poppler::Document* document);
    void Call_chapterSelector(const QModelIndex &index);
    void jumpToChapterByIndex(int chapterIndex, QAbstractItemModel *bookmarkModel);

signals:
    void navigateToPage(int page);

private:
    QGraphicsView *m_pdfView;
    Poppler::Document *m_document;
};

#endif // CHAPTERHANDLER_H
