#include "handlesearch.h"
#include <QTimer>

HandleSearch::HandleSearch(QPdfView* pdfView,QPdfSearchModel* searchModel,QObject *parent)
    : QObject{parent}, m_pdfView(pdfView),m_searchModel(searchModel),m_progressTimer(nullptr), m_totalResults(0), m_visibleResults(0), m_lastReportedProgress(0)
{
    m_searchModel->setDocument(m_pdfView->document());

    connect(m_searchModel, &QPdfSearchModel::searchStringChanged, this, [this]() {
        if (!m_searchModel->searchString().isEmpty()) {
            m_totalResults = 0;
            m_visibleResults = 0;
            m_lastReportedProgress = 0;
            emit searchStarted();

            if (!m_progressTimer) {
                m_progressTimer = new QTimer(this);
                connect(m_progressTimer, &QTimer::timeout, this, &HandleSearch::updateProgressTracking);
            }
            m_progressTimer->start(1800);
        }
    });
}

HandleSearch::~HandleSearch()
{
    if (m_progressTimer) {
        m_progressTimer->stop();
        delete m_progressTimer;
    }
}

void HandleSearch::updateProgressTracking()
{
    int currentTotal = m_searchModel->rowCount(QModelIndex());

    if (currentTotal > m_totalResults) {
        m_totalResults = currentTotal;
    }

    int newVisible = m_visibleResults + qMax(1, m_totalResults / 20);
    m_visibleResults = qMin(newVisible, m_totalResults);

    int progress = m_totalResults > 0 ? (m_visibleResults * 100) / m_totalResults : 0;

    if (abs(progress - m_lastReportedProgress) >= 5 || progress == 100) {
        emit searchProgress(progress, m_visibleResults);
        m_lastReportedProgress = progress;
    }

    if (m_visibleResults >= m_totalResults && m_totalResults > 0) {
        m_progressTimer->stop();
        emit searchCompleted(m_totalResults);
    }
}

void HandleSearch::Call_handleSearchResultSelection(const QModelIndex &current)
{
    if (!current.isValid()) return;

    const int page = current.data(static_cast<int>(QPdfSearchModel::Role::Page)).toInt();
    const QPointF location = current.data(static_cast<int>(QPdfSearchModel::Role::Location)).toPointF();

    if (m_pdfView->pageNavigator()) {
        m_pdfView->pageNavigator()->jump(page, location);
        m_pdfView->setCurrentSearchResultIndex(current.row());
    }
}

void HandleSearch::highlightSearchText(const QString &text)
{
    if (m_searchModel) {
        m_searchModel->setSearchString(text);
        if (!text.isEmpty()) {
            m_pdfView->update();
        }
    }
}
