#ifndef HANDLESEARCH_H
#define HANDLESEARCH_H

#include <QObject>
#include <QGraphicsView>
#include <QStandardItemModel>
#include "popplerwrapper.h"

class HandleSearch : public QObject
{
    Q_OBJECT
public:
    explicit HandleSearch(QGraphicsView* pdfView, QObject *parent = nullptr);
    ~HandleSearch();

    void Call_handleSearchResultSelection(const QModelIndex& current);
    void setCurrentManualPath(const QString &path);
    void performSearch(const QString &text);
    void removeDuplicateSearchResults();
    void cancelSearch();
    QStandardItemModel* searchModel() const { return m_searchModel; }
    PopplerWrapper* popplerWrapper() const { return m_popplerWrapper; }

signals:
    void searchStarted();
    void searchProgress(int percentage);
    void searchCompleted(int totalResults);
    void searchMatchFound(int page);

private:
    void performQuickSearch(const QString &text);

    QGraphicsView* m_pdfView;
    PopplerWrapper* m_popplerWrapper;
    QStandardItemModel* m_searchModel;
    QString m_currentManualPath;
    int m_totalPages;
    int m_pagesProcessed;
    bool m_searchCancelled = false;
    QString m_currentSearchText;
};

#endif // HANDLESEARCH_H
