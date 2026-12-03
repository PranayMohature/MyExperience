#ifndef CHAPTERHANDLER_H
#define CHAPTERHANDLER_H

#include <QObject>
#include <QPdfView>
#include <QModelIndex>
#include <QPdfBookmarkModel>

class ChapterHandler : public QObject
{
    Q_OBJECT
public:
    explicit ChapterHandler(QPdfView *pdfView, QObject *parent = nullptr);
    void Call_chapterSelector(const QModelIndex &index);
    void jumpToChapterByIndex(int chapterIndex, QPdfBookmarkModel *bookmarkModel);

private:
    QPdfView *m_pdfView;
};

#endif // CHAPTERHANDLER_H

