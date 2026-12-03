#include "navigator.h"

Navigator::Navigator(QPdfView* pdfView, QPdfDocument* document, QObject *parent)
    : QObject{parent},
    m_pdfView(pdfView),
    m_document(document)
{}

bool Navigator::previousPage()
{
    auto nav = m_pdfView->pageNavigator();
    int currentPage = nav->currentPage();

    if (currentPage > 0) {
        nav->jump(currentPage - 1, {}, nav->currentZoom());
        return true;
    }
    return false;
}

bool Navigator::nextPage()
{
    auto nav = m_pdfView->pageNavigator();
    int currentPage = nav->currentPage();

    if (currentPage < m_document->pageCount() - 1) {
        nav->jump(currentPage + 1, {}, nav->currentZoom());
        return true;
    }
    return false;
}

void Navigator::jumpToPage(int page)
{
    auto nav = m_pdfView->pageNavigator();
    nav->jump(page, {}, nav->currentZoom());
}

QString Navigator::currentPageInfo() const
{
    auto nav = m_pdfView->pageNavigator();
    return QString("%1 of %2").arg(nav->currentPage() + 1).arg(m_document->pageCount());
}
