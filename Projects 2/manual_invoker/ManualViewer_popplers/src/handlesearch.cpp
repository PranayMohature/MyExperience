#include "handlesearch.h"
#include <QDebug>
#include <QCoreApplication>
#include <QRegularExpression>
#include <QTimer>

HandleSearch::HandleSearch(QGraphicsView* pdfView, QObject *parent)
    : QObject(parent),
    m_pdfView(pdfView),
    m_popplerWrapper(new PopplerWrapper(this)),
    m_searchModel(new QStandardItemModel(this)),
    m_totalPages(0),
    m_pagesProcessed(0)
{
    m_searchModel->setHorizontalHeaderLabels({tr("Page"), tr("Context")});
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
        m_searchCancelled = true;
        m_searchModel->clear();
        return;
    }

    m_searchCancelled = true;
    QCoreApplication::processEvents();

    QTimer::singleShot(10, this, [this, text]() {
        m_pagesProcessed = 0;
        emit searchStarted();

        m_searchModel->clear();
        m_searchModel->setHorizontalHeaderLabels({tr("Page"), tr("Context")});

        if (!m_popplerWrapper->isDocumentLoaded() && !m_currentManualPath.isEmpty()) {
            m_popplerWrapper->loadDocument(m_currentManualPath);
            m_totalPages = m_popplerWrapper->pageCount();
        }

        performQuickSearch(text);
    });
}

void HandleSearch::performQuickSearch(const QString &text)
{
    if (!m_popplerWrapper || !m_popplerWrapper->isDocumentLoaded()) {
        qWarning() << "PopplerWrapper not initialized or document not loaded";
        emit searchCompleted(0);
        return;
    }
    m_searchModel->clear();
    m_searchModel->setHorizontalHeaderLabels({tr("Page"), tr("Context")});

    if (text.length() < 1) {
        emit searchCompleted(0);
        return;
    }

    m_currentSearchText = text.trimmed();
    m_searchCancelled = false;

    int totalMatches = 0;
    QString searchText = m_currentSearchText;

    for (int page = 0; page < m_totalPages; ++page) {
        if (m_searchCancelled) {

            m_searchModel->clear();
            m_searchModel->setHorizontalHeaderLabels({tr("Page"), tr("Context")});
            return;
        }

        QList<QRectF> matches = m_popplerWrapper->searchText(page, searchText);
        QSizeF pageSize = m_popplerWrapper->getPageSize(page);

        // Deduplicate close matches
        QList<QRectF> uniqueMatches;
        for (const QRectF& match : std::as_const(matches)) {
            bool isDuplicate = false;
            for (const QRectF& existing : uniqueMatches) {
                if (qAbs(match.x() - existing.x()) < 10.0 &&
                    qAbs(match.y() - existing.y()) < 10.0) {
                    isDuplicate = true;
                    break;
                }
            }
            if (!isDuplicate) {
                uniqueMatches.append(match);
            }
        }

        for (int matchIndex = 0; matchIndex < uniqueMatches.size(); ++matchIndex) {
            if (m_searchCancelled) {
                m_searchModel->clear();
                m_searchModel->setHorizontalHeaderLabels({tr("Page"), tr("Context")});
                return;
            }

            const QRectF& match = uniqueMatches[matchIndex];

            QRectF contextRect = match.adjusted(-80, -3, 120, 3);
            contextRect.setLeft(qMax(0.0, contextRect.left()));
            contextRect.setTop(qMax(0.0, contextRect.top()));
            contextRect.setRight(qMin(pageSize.width(), contextRect.right()));
            contextRect.setBottom(qMin(pageSize.height(), contextRect.bottom()));

            QString context = m_popplerWrapper->getText(page, contextRect);
            context = context.replace("\n", " ").simplified();

            if (!context.contains(searchText, Qt::CaseInsensitive)) {
                continue;
            }

            totalMatches++;
            int pos = context.indexOf(searchText, 0, Qt::CaseInsensitive);

            if (context.length() > 120) {
                if (pos > 50) {
                    context = "..." + context.mid(pos - 50, 100) + "...";
                } else {
                    context = context.left(100) + "...";
                }
            }

            QList<QStandardItem*> rowItems;

            QStandardItem *pageItem = new QStandardItem(QString::number(page + 1));
            pageItem->setData(page, Qt::UserRole);
            pageItem->setData(matchIndex, Qt::UserRole + 1);
            pageItem->setEditable(false);

            QString highlightedContext = context;
            QRegularExpression regex(QString("\\b(%1)\\b").arg(QRegularExpression::escape(searchText)),
                                     QRegularExpression::CaseInsensitiveOption);
            highlightedContext.replace(regex, "<b>\\1</b>");

            if (!highlightedContext.contains("<b>")) {
                highlightedContext.replace(searchText, "<b>" + searchText + "</b>", Qt::CaseInsensitive);
            }

            QStandardItem *contextItem = new QStandardItem();
            contextItem->setData(highlightedContext, Qt::DisplayRole);
            contextItem->setData(page, Qt::UserRole);
            contextItem->setData(matchIndex, Qt::UserRole + 1);
            contextItem->setEditable(false);

            rowItems << pageItem << contextItem;
            m_searchModel->appendRow(rowItems);
        }

        m_pagesProcessed++;
        int progress = 100 * m_pagesProcessed / m_totalPages;
        emit searchProgress(progress);

        if (page % 5 == 0) {
            QCoreApplication::processEvents();
        }
    }

    if (!m_searchCancelled) {
        emit searchCompleted(totalMatches);
    }
}

void HandleSearch::cancelSearch()
{
    m_searchCancelled = true;

    m_searchModel->clear();
    m_searchModel->setHorizontalHeaderLabels({tr("Page"), tr("Context")});
}

void HandleSearch::removeDuplicateSearchResults()
{
    if (!m_searchModel) return;

    QSet<QString> uniqueEntries;
    QList<int> rowsToRemove;

    for (int row = 0; row < m_searchModel->rowCount(); ++row) {
        QStandardItem* pageItem = m_searchModel->item(row, 0);
        QStandardItem* contextItem = m_searchModel->item(row, 1);

        if (pageItem && contextItem) {
            int page = pageItem->data(Qt::UserRole).toInt();
            int matchIndex = pageItem->data(Qt::UserRole + 1).toInt();
            QString uniqueKey = QString("%1|%2").arg(page).arg(matchIndex);

            if (uniqueEntries.contains(uniqueKey)) {
                rowsToRemove.append(row);
            } else {
                uniqueEntries.insert(uniqueKey);
            }
        }
    }

    for (int i = rowsToRemove.size() - 1; i >= 0; --i) {
        m_searchModel->removeRow(rowsToRemove[i]);
    }
}

void HandleSearch::Call_handleSearchResultSelection(const QModelIndex &current)
{
    if (!current.isValid()) return;

    int page = current.sibling(current.row(), 0).data(Qt::UserRole).toInt();
    emit searchMatchFound(page);
}
