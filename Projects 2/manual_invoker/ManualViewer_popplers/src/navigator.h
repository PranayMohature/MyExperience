#ifndef NAVIGATOR_H
#define NAVIGATOR_H

#include <QObject>

class MainWindow;

class Navigator : public QObject
{
    Q_OBJECT
public:
    explicit Navigator(MainWindow *mainWindow, QObject *parent = nullptr);

    bool previousPage();
    bool nextPage();
    void jumpToPage(int page);
    QString currentPageInfo() const;
    int currentPage() const { return m_currentPage; }
    void setCurrentPage(int page) { m_currentPage = page; }

private:
    MainWindow *m_mainWindow;
    int m_currentPage = 0;
};

#endif // NAVIGATOR_H
