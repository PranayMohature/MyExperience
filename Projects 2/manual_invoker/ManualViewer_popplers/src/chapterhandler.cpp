#include "chapterhandler.h"
#include <QStandardItemModel>

ChapterHandler::ChapterHandler(QGraphicsView *pdfView,QObject *parent)
    : QObject{parent}, m_pdfView(pdfView), m_document(nullptr)
{}

void ChapterHandler::setDocument(Poppler::Document* document) {
    m_document = document;
}

void ChapterHandler::Call_chapterSelector(const QModelIndex &index)
{
    if (!index.isValid() || !m_document) return;

    int page = index.data(Qt::UserRole).toInt();
    if (page > 0) {
        emit navigateToPage(page - 1);
    }
}

void ChapterHandler::jumpToChapterByIndex(int chapterIndex, QAbstractItemModel *bookmarkModel)
{
    if (!bookmarkModel || chapterIndex < 0 || !m_document) return;

    QModelIndex targetIndex = bookmarkModel->index(chapterIndex, 0);
    if (targetIndex.isValid()) {
        Call_chapterSelector(targetIndex);
    }
}
