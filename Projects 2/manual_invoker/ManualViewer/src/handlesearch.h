#ifndef HANDLESEARCH_H
#define HANDLESEARCH_H

#include <QObject>
#include <QPdfView>
#include <QPdfPageNavigator>
#include <QPdfSearchModel>
#include <QModelIndex>
#include <QTimer>

class HandleSearch : public QObject
{
    Q_OBJECT
public:
    explicit HandleSearch(QPdfView* pdfView,QPdfSearchModel* searchModel,QObject *parent = nullptr);

    ~HandleSearch();

    void Call_handleSearchResultSelection(const QModelIndex& current);
    void highlightSearchText(const QString &text);
    int currentResultCount() const { return m_visibleResults; }
    void updateProgressTracking();

signals:
    void searchStarted();
    void searchProgress(int percentage, int visibleResults);
    void searchCompleted(int totalResults);

private:
    QPdfView* m_pdfView;
    QPdfSearchModel* m_searchModel;
    QTimer* m_progressTimer;
    int m_totalResults;
    int m_visibleResults;
    int m_lastReportedProgress;
};

#endif // HANDLESEARCH_H
