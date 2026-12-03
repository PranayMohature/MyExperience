#ifndef PDFSELECTIONHANDLER_H
#define PDFSELECTIONHANDLER_H

#include <QObject>
#include <QGraphicsView>
#include <poppler-qt6.h>
#include <QShortcut>
#include <QTimer>
#include <QGraphicsRectItem>
#include "popplerwrapper.h"

class PdfSelectionHandler : public QObject
{
    Q_OBJECT

public:
    explicit PdfSelectionHandler(QGraphicsView *pdfView, QObject *parent = nullptr);
    ~PdfSelectionHandler();
    void setCurrentManualPath(const QString &path);
    void setCurrentPage(int page);
    void setDocument(Poppler::Document* document);
    void clearSelection();
    bool eventFilter(QObject *watched, QEvent *event) override;

public slots:
    void copySelectedText();

signals:
    void linkClicked(int page);
    void linkClickedForToc(int page);
    void externalLinkClicked(const QString &url);

private:
    void handleMousePressEvent(QMouseEvent *event);
    void handleMouseMoveEvent(QMouseEvent *event);
    void handleMouseReleaseEvent(QMouseEvent *event);
    QPointF viewportToPage(const QPoint &point) const;
    QRectF viewportToPage(const QRectF &rect) const;
    QPointF pageToViewport(const QPointF &point) const;
    QRectF pageToViewport(const QRectF &rect) const;
    void updateSelectedText();
    void updateSelectionVisual();
    void drawHighlightRect(const QRectF &docRect, const QSizeF &pageSize, const QRectF &itemRect, QGraphicsPixmapItem *pageItem);
    void showContextMenu(const QPoint &pos);
    void updateCursor(const QPoint &pos);
    QGraphicsPixmapItem* getCurrentPageItem() const;
    int getPageNumberFromPosition(const QPoint &viewportPos) const;
    int detectPageFromItem(QGraphicsPixmapItem *targetItem) const;
    void handleLinkClick(const QPointF &pagePoint);
    bool isPointOnLink(const QPointF &pagePoint, Poppler::Link **outLink);

    QGraphicsView *m_pdfView;
    Poppler::Document *m_document;
    PopplerWrapper *m_popplerWrapper;
    bool m_selecting;
    QShortcut *m_copyShortcut;
    QString m_currentManualPath;
    int m_currentPage;
    QPoint m_startPos;
    QRectF m_selectionRect;
    QString m_selectedText;
    QTimer* m_cursorUpdateTimer;
    QList<QRectF> m_selectionBounds;
    QGraphicsRectItem *m_selectionVisualItem;
    QList<QGraphicsRectItem*> m_highlightItems;
    QGraphicsPixmapItem *m_activePageItem;
};

#endif // PDFSELECTIONHANDLER_H
