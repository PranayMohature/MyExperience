#ifndef ZOOMSELECTOR_H
#define ZOOMSELECTOR_H

#include <QComboBox>
#include <QPdfView>

class ZoomSelector : public QComboBox
{
    Q_OBJECT

public:
    explicit ZoomSelector(QWidget *parent = nullptr);

    QPdfView::ZoomMode zoomMode() const { return m_zoomMode; }
    qreal zoomFactor() const { return m_zoomFactor; }

public slots:
    void setZoomFactor(qreal zoomFactor);
    void setZoomMode(QPdfView::ZoomMode mode);
    void reset();

signals:
    void zoomModeChanged(QPdfView::ZoomMode zoomMode);
    void zoomFactorChanged(qreal zoomFactor);

private slots:
    void onCurrentTextChanged(const QString &text);

private:
    QPdfView::ZoomMode m_zoomMode = QPdfView::ZoomMode::Custom;
    qreal m_zoomFactor = 1.0;
    bool m_updating = false;
};

#endif // ZOOMSELECTOR_H
