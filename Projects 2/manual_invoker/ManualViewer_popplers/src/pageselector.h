#ifndef PAGESELECTOR_H
#define PAGESELECTOR_H

#include <QWidget>
#include <QSpinBox>
#include <QLabel>

class PageSelector : public QWidget
{
    Q_OBJECT

public:
    explicit PageSelector(QWidget *parent = nullptr);

    void setPageCount(int count);
    void setCurrentPage(int page);
    int currentPage() const;

signals:
    void pageChanged(int page);

private:
    QSpinBox *m_pageSpinBox;
    QLabel *m_pageLabel;
    QTimer *m_typingTimer;
    int m_pageCount;
    bool m_isUpdating;
};

#endif // PAGESELECTOR_H
