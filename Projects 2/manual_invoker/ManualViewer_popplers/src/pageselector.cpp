#include "pageselector.h"
#include <QHBoxLayout>
#include <QTimer>
#include <QLineEdit>

PageSelector::PageSelector(QWidget *parent)
    : QWidget(parent)
    , m_pageSpinBox(new QSpinBox(this))
    , m_pageLabel(new QLabel(this))
    , m_pageCount(0)
    , m_isUpdating(false)
    , m_typingTimer(new QTimer(this))
{
    QHBoxLayout *layout = new QHBoxLayout(this);
    layout->setContentsMargins(5, 0, 5, 0);

    m_pageSpinBox->setMinimum(1);
    m_pageSpinBox->setMaximum(1);
    m_pageSpinBox->setValue(1);
    m_pageSpinBox->setMinimumWidth(60);
    m_pageSpinBox->setToolTip("Current page number - type to jump to page");

    m_pageSpinBox->setButtonSymbols(QAbstractSpinBox::NoButtons);
    m_pageSpinBox->setAlignment(Qt::AlignRight);
    m_pageSpinBox->setFocusPolicy(Qt::StrongFocus);
    m_pageLabel->setText("/ 1");
    m_pageLabel->setMinimumWidth(10);

    layout->addWidget(m_pageSpinBox);
    layout->addWidget(m_pageLabel);

    m_typingTimer->setSingleShot(true);
    m_typingTimer->setInterval(1500);
    connect(m_typingTimer, &QTimer::timeout, this, [this]() {
        if (!m_isUpdating) {
            emit pageChanged(m_pageSpinBox->value() - 1);
        }
    });

    connect(m_pageSpinBox, &QSpinBox::editingFinished, this, [this]() {
        m_typingTimer->stop();
        if (!m_isUpdating) {
            emit pageChanged(m_pageSpinBox->value() - 1);
        }
    });

    QLineEdit *lineEdit = m_pageSpinBox->findChild<QLineEdit*>();
    if (lineEdit) {
        connect(lineEdit, &QLineEdit::textEdited, this, [this](const QString &) {
            if (!m_isUpdating) {
                m_typingTimer->start();
            }
        });
    }
}



void PageSelector::setPageCount(int count)
{
    m_pageCount = count;
    m_pageSpinBox->setMaximum(qMax(1, count));
    m_pageLabel->setText(QString("/ %1").arg(count));
}

void PageSelector::setCurrentPage(int page)
{
    m_isUpdating = true;
    m_typingTimer->stop();
    m_pageSpinBox->blockSignals(true);
    m_pageSpinBox->setValue(page + 1);  // Convert from 0-based to 1-based
    m_pageSpinBox->blockSignals(false);
    m_isUpdating = false;
}

int PageSelector::currentPage() const
{
    return m_pageSpinBox->value() - 1;  // Convert to 0-based
}
