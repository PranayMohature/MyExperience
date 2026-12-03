#include "zoomselector.h"
#include <QLineEdit>

ZoomSelector::ZoomSelector(QWidget *parent)
    : QComboBox(parent)
{
    setEditable(true);
    addItem("Fit");
    addItem("Full");
    addItem("12%");
    addItem("25%");
    addItem("33%");
    addItem("50%");
    addItem("66%");
    addItem("75%");
    addItem("100%");

    connect(this, &QComboBox::currentTextChanged,
            this, &ZoomSelector::onCurrentTextChanged);

    connect(lineEdit(), &QLineEdit::editingFinished,
            this, [this](){ onCurrentTextChanged(lineEdit()->text()); });

    reset();
}

void ZoomSelector::setZoomFactor(qreal zoomFactor)
{
    if (qFuzzyCompare(m_zoomFactor, zoomFactor) || m_updating)
        return;

    m_updating = true;
    m_zoomFactor = zoomFactor;

    if (m_zoomMode == QPdfView::ZoomMode::Custom) {
        setCurrentText(QString::number(qRound(zoomFactor * 100)) + "%");
    }
    m_updating = false;
}

void ZoomSelector::setZoomMode(QPdfView::ZoomMode mode)
{
    if (m_zoomMode == mode || m_updating)
        return;

    m_updating = true;
    m_zoomMode = mode;

    switch (mode) {
    case QPdfView::ZoomMode::FitToWidth:
        setCurrentText("Fit");
        break;
    case QPdfView::ZoomMode::FitInView:
        setCurrentText("Full");
        break;
    case QPdfView::ZoomMode::Custom:
        break;
    }
    m_updating = false;
}

void ZoomSelector::reset()
{
    setZoomMode(QPdfView::ZoomMode::Custom);
    setZoomFactor(1.0);
}

void ZoomSelector::onCurrentTextChanged(const QString &text)
{
    if (m_updating)
        return;

    if (text == "Full") {
        m_zoomMode = QPdfView::ZoomMode::FitInView;
        emit zoomModeChanged(m_zoomMode);
        emit zoomFactorChanged(m_zoomFactor);
    }
    else if (text == "Fit") {
        m_zoomMode = QPdfView::ZoomMode::FitToWidth;
        emit zoomModeChanged(m_zoomMode);
        emit zoomFactorChanged(m_zoomFactor);
    }
    else {
        QString withoutPercent(text);
        withoutPercent.remove('%');

        bool ok = false;
        const int zoomLevel = withoutPercent.toInt(&ok);
        if (ok) {
            m_zoomMode = QPdfView::ZoomMode::Custom;
            m_zoomFactor = zoomLevel / 100.0;
            emit zoomModeChanged(m_zoomMode);
            emit zoomFactorChanged(m_zoomFactor);
        }
    }
}
