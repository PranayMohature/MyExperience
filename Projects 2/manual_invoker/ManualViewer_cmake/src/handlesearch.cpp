#include "handlesearch.h"
#include <QDebug>
#include <QCoreApplication>

HandleSearch::HandleSearch(QPdfView* pdfView, QPdfSearchModel* searchModel, QObject *parent)
    : QObject(parent),
    m_pdfView(pdfView),
    m_searchModel(searchModel),
    m_popplerWrapper(new PopplerWrapper(this)),
    m_totalPages(0),
    m_pagesProcessed(0)
{
   m_searchModel->setDocument(m_pdfView->document());
}

HandleSearch::~HandleSearch()
{
}

void HandleSearch::setCurrentManualPath(const QString &path)
{
    if (m_currentManualPath != path) {
        m_currentManualPath = path;
        m_popplerWrapper->loadDocument(path);
        if (m_popplerWrapper->isDocumentLoaded()) {
            m_totalPages = m_popplerWrapper->pageCount();
        }
    }
}

void HandleSearch::performSearch(const QString &text)
{
    if (text.isEmpty()) {
        m_searchModel->setSearchString("");
        return;
    }

    m_pagesProcessed = 0;
    m_totalPages = m_popplerWrapper->isDocumentLoaded() ?
                       m_popplerWrapper->pageCount() : 0;

    emit searchStarted();

    m_searchModel->setSearchString(text);
    int qtResults = m_searchModel->rowCount(QModelIndex());
    emit searchProgress(50, qtResults);

    performQuickSearch(text);
}

void HandleSearch::performQuickSearch(const QString &text)
{
    if (!m_popplerWrapper->isDocumentLoaded() && !m_currentManualPath.isEmpty()) {
        m_popplerWrapper->loadDocument(m_currentManualPath);
        m_totalPages = m_popplerWrapper->pageCount();
    }

    if (m_popplerWrapper->isDocumentLoaded()) {
        int totalMatches = 0;

        for (int page = 0; page < m_totalPages; ++page) {
            QList<QRectF> matches = m_popplerWrapper->searchText(page, text);
            totalMatches += matches.size();

            m_pagesProcessed++;
            int progress = 50 + (50 * m_pagesProcessed) / m_totalPages;
            emit searchProgress(progress, totalMatches + m_searchModel->rowCount(QModelIndex()));
            QCoreApplication::processEvents();
        }

        emit searchCompleted(totalMatches + m_searchModel->rowCount(QModelIndex()));
    } else {
        emit searchCompleted(m_searchModel->rowCount(QModelIndex()));
    }
}

void HandleSearch::Call_handleSearchResultSelection(const QModelIndex &current)
{
    if (!current.isValid()) return;

    const int page = current.data(static_cast<int>(QPdfSearchModel::Role::Page)).toInt();
    const QPointF location = current.data(static_cast<int>(QPdfSearchModel::Role::Location)).toPointF();
    emit searchMatchFound(page, location);
    if (m_pdfView->pageNavigator()) {
        m_pdfView->pageNavigator()->jump(page, location);
        m_pdfView->setCurrentSearchResultIndex(current.row());
    }
}
