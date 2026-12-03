#include "navigator.h"
#include "mainwindow.h"

Navigator::Navigator(MainWindow *mainWindow, QObject *parent)
    : QObject(parent), m_mainWindow(mainWindow)
{}

bool Navigator::previousPage()
{
    if (m_currentPage > 0) {
        m_currentPage--;
        m_mainWindow->renderPage(m_currentPage);
        return true;
    }
    return false;
}

bool Navigator::nextPage()
{
    if (m_currentPage < m_mainWindow->documentPageCount() - 1) {
        m_currentPage++;
        m_mainWindow->renderPage(m_currentPage);
        return true;
    }
    return false;
}

void Navigator::jumpToPage(int page)
{
    m_currentPage = qBound(0, page, m_mainWindow->documentPageCount() - 1);
    m_mainWindow->renderPage(m_currentPage);
}

QString Navigator::currentPageInfo() const
{
    return QString("%1 of %2").arg(m_currentPage + 1)
    .arg(m_mainWindow->documentPageCount());
}
