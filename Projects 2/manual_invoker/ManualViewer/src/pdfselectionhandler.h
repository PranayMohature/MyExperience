#ifndef PDFSELECTIONHANDLER_H
#define PDFSELECTIONHANDLER_H
#include <QObject>
#include <QPdfDocument>
#include <QPdfView>
#include <QClipboard>
#include <QShortcut>
#include <QPainter>
#include <QPdfPageNavigator>
class PdfSelectionHandler : public QObject
{
    Q_OBJECT
public:
    explicit PdfSelectionHandler(QPdfView *pdfView, QPdfDocument *document, QObject *parent = nullptr);
    ~PdfSelectionHandler();
    bool eventFilter(QObject *watched, QEvent *event) override;
public slots:
    void copySelectedText();
private:
    void handleMousePressEvent(QMouseEvent *event);
    void handleMouseMoveEvent(QMouseEvent *event);
    void handleMouseReleaseEvent(QMouseEvent *event);
    void showContextMenu(const QPoint &pos);
    void drawSelection();
    void updateSelectedText();
    QPointF viewportToDocument(const QPoint &point) const;

    QPdfView *m_pdfView;
    QPdfDocument *m_document;
    QRectF m_selectionRect;
    QPoint m_startPos;
    bool m_selecting;
    QShortcut *m_copyShortcut;
    QString m_selectedText;
    QList<QRectF> m_selectionBounds;
};
#endif // PDFSELECTIONHANDLER_H
