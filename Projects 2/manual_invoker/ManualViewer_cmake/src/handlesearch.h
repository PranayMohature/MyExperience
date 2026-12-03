#ifndef HANDLESEARCH_H
#define HANDLESEARCH_H

#include <QObject>
#include <QPdfView>
#include <QPdfPageNavigator>
#include <QPdfSearchModel>
#include <QModelIndex>
#include "popplerwrapper.h"

class HandleSearch : public QObject
{
    Q_OBJECT
public:
    explicit HandleSearch(QPdfView* pdfView, QPdfSearchModel* searchModel, QObject *parent = nullptr);
    ~HandleSearch();

    void Call_handleSearchResultSelection(const QModelIndex& current);
    void performSearch(const QString &text);
    void setCurrentManualPath(const QString &path);

signals:
    void searchStarted();
    void searchProgress(int percentage, int visibleResults);
    void searchCompleted(int totalResults);
    void searchMatchFound(int page, const QPointF &location);

private:
    void performQuickSearch(const QString &text);

    QPdfView* m_pdfView;
    QPdfSearchModel* m_searchModel;
    PopplerWrapper* m_popplerWrapper;
    QString m_currentManualPath;
    int m_totalPages;
    int m_pagesProcessed;
};

#endif // HANDLESEARCH_H
