#include "pdfselectionhandler.h"
#include <QMouseEvent>
#include <QMenu>
#include <QApplication>
#include <QPainter>
#include <QTimer>
#include <QDebug>

PdfSelectionHandler::PdfSelectionHandler(QPdfView *pdfView, QPdfDocument *document, QObject *parent)
    : QObject(parent),
    m_pdfView(pdfView),
    m_document(document),
    m_selecting(false),
    m_selectionBounds()
{

    m_pdfView->viewport()->installEventFilter(this);
    m_pdfView->setCursor(Qt::IBeamCursor);

    m_copyShortcut = new QShortcut(QKeySequence::Copy, m_pdfView);
    connect(m_copyShortcut, &QShortcut::activated, this, &PdfSelectionHandler::copySelectedText);
}

PdfSelectionHandler::~PdfSelectionHandler()
{
    delete m_copyShortcut;
}

bool PdfSelectionHandler::eventFilter(QObject *watched, QEvent *event)
{
    if (watched == m_pdfView->viewport()) {
        switch (event->type()) {
        case QEvent::MouseButtonPress:
            handleMousePressEvent(static_cast<QMouseEvent*>(event));
            return true;
        case QEvent::MouseMove:
            if (m_selecting) {
                handleMouseMoveEvent(static_cast<QMouseEvent*>(event));
                return true;
            }
            break;
        case QEvent::MouseButtonRelease:
            if (m_selecting) {
                handleMouseReleaseEvent(static_cast<QMouseEvent*>(event));
                return true;
            }
            break;
        case QEvent::Paint:
        {
            QPaintEvent *paintEvent = static_cast<QPaintEvent*>(event);
            QPainter painter(m_pdfView->viewport());
            painter.setClipRect(paintEvent->rect());
            painter.end();
            drawSelection();
        }
            return false;
        case QEvent::ContextMenu:
            showContextMenu(static_cast<QContextMenuEvent*>(event)->pos());
            return true;
        default:
            break;
        }
    }
    return QObject::eventFilter(watched, event);
}

void PdfSelectionHandler::handleMousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        m_startPos = event->pos();
        m_selecting = true;
        m_selectionRect = QRectF();
        m_selectedText.clear();
        m_selectionBounds.clear();
        m_pdfView->viewport()->update();
    }
}

void PdfSelectionHandler::handleMouseMoveEvent(QMouseEvent *event)
{
    if (m_selecting) {
        m_selectionRect = QRectF(m_startPos, event->pos()).normalized();
        updateSelectedText();
        m_pdfView->viewport()->update();
    }
}

void PdfSelectionHandler::handleMouseReleaseEvent(QMouseEvent *event)
{
    Q_UNUSED(event);
    if (m_selecting) {
        m_selecting = false;
        updateSelectedText();
        m_pdfView->viewport()->update();
    }
}

QPointF PdfSelectionHandler::viewportToDocument(const QPoint &point) const
{

    const int page = m_pdfView->pageNavigator()->currentPage();
    if (page < 0 || page >= m_document->pageCount())
        return QPointF();

    const QSizeF pageSize = m_document->pagePointSize(page);
    if (pageSize.isEmpty())
        return QPointF();

    const QSize viewportSize = m_pdfView->viewport()->size();
    if (viewportSize.isEmpty())
        return QPointF();

    const qreal xScale = pageSize.width() / viewportSize.width();
    const qreal yScale = pageSize.height() / viewportSize.height();

    const qreal zoom = m_pdfView->zoomFactor();
    const qreal effectiveXScale = xScale / zoom;
    const qreal effectiveYScale = yScale / zoom;

    return QPointF(point.x() * effectiveXScale, point.y() * effectiveYScale);
}

void PdfSelectionHandler::updateSelectedText()
{
    if (m_selectionRect.isNull() || !m_document || m_document->pageCount() == 0)
        return;

    const int page = m_pdfView->pageNavigator()->currentPage();
    if (page < 0 || page >= m_document->pageCount())
        return;

    const QPointF startPoint = viewportToDocument(m_selectionRect.topLeft().toPoint());
    const QPointF endPoint = viewportToDocument(m_selectionRect.bottomRight().toPoint());

    const QPdfSelection selection = m_document->getSelection(page, startPoint, endPoint);
    m_selectedText = selection.text();

    m_selectionBounds.clear();
    if (!selection.bounds().isEmpty()) {
        const QSizeF pageSize = m_document->pagePointSize(page);
        const QSize viewportSize = m_pdfView->viewport()->size();
        const qreal zoom = m_pdfView->zoomFactor();
        const qreal xScale = viewportSize.width() / (pageSize.width() * zoom);
        const qreal yScale = viewportSize.height() / (pageSize.height() * zoom);

        for (const QPolygonF &polygon : selection.bounds()) {
            if (!polygon.isEmpty()) {
                QRectF bound = polygon.boundingRect();
                QRectF viewportRect(
                    bound.left() * xScale,
                    bound.top() * yScale,
                    bound.width() * xScale,
                    bound.height() * yScale
                    );
                m_selectionBounds << viewportRect;
            }
        }
    }
}

void PdfSelectionHandler::drawSelection()
{
    if (!m_selectionBounds.isEmpty()) {
        QPainter painter(m_pdfView->viewport());
        painter.setPen(Qt::NoPen);
        painter.setBrush(QColor(180, 213, 254, 120)); // Light blue

        for (const QRectF &rect : std::as_const(m_selectionBounds)) {
            painter.drawRect(rect);
        }
    }
}

void PdfSelectionHandler::showContextMenu(const QPoint &pos)
{
    if (m_selectedText.isEmpty())
        return;

    QMenu menu;
    QAction *copyAction = menu.addAction(tr("Copy"));
    connect(copyAction, &QAction::triggered, this, &PdfSelectionHandler::copySelectedText);
    menu.exec(m_pdfView->viewport()->mapToGlobal(pos));
}

void PdfSelectionHandler::copySelectedText()
{
    if (!m_selectedText.isEmpty()) {
        QClipboard *clipboard = QApplication::clipboard();
        clipboard->setText(m_selectedText);

        if (auto *view = m_pdfView->viewport()) {
            view->update();
            QTimer::singleShot(200, view, [view]() { view->update(); });
        }
    }
}
