#include "chapterhandler.h"
#include "QPdfPageNavigator"
#include "QPdfBookmarkModel"

ChapterHandler::ChapterHandler(QPdfView *pdfView, QObject *parent)
    : QObject{parent}, m_pdfView(pdfView)
{}

void ChapterHandler::Call_chapterSelector(const QModelIndex &index)
{
    if (!index.isValid())
        return;

    const int page = index.data(int(QPdfBookmarkModel::Role::Page)).toInt();
    const qreal zoomLevel = index.data(int(QPdfBookmarkModel::Role::Level)).toReal();
    m_pdfView->pageNavigator()->jump(page, {}, zoomLevel);
}

void ChapterHandler::jumpToChapterByIndex(int chapterIndex, QPdfBookmarkModel *bookmarkModel)
{
    if (!bookmarkModel || chapterIndex < 0)
        return;

    QModelIndexList chapters;
    for (int i = 0; i < bookmarkModel->rowCount(); ++i) {
        chapters.append(bookmarkModel->index(i, 0));
    }

    if (chapterIndex < chapters.size()) {
        Call_chapterSelector(chapters[chapterIndex]);
    }
}


