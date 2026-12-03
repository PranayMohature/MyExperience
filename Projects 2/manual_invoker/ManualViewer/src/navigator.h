#ifndef NAVIGATOR_H
#define NAVIGATOR_H

#include <QObject>
#include <QPdfView>
#include <QPdfPageNavigator>
#include <QPdfDocument>

class Navigator : public QObject
{
    Q_OBJECT
public:
    explicit Navigator(QPdfView* pdfView, QPdfDocument* document, QObject *parent = nullptr);

    bool previousPage();
    bool nextPage();
    void jumpToPage(int page);

    QString currentPageInfo() const;

private:
    QPdfView* m_pdfView;
    QPdfDocument* m_document;
};

#endif // NAVIGATOR_H
