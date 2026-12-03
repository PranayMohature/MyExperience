#include "pdfselectionhandler.h"
#include <QMouseEvent>
#include <QMenu>
#include <QApplication>
#include <QPainter>
#include <QTimer>
#include <QDebug>
#include <QClipboard>
#include <QGraphicsItem>
#include <QGraphicsPixmapItem>
#include <limits>
#include <algorithm>

PdfSelectionHandler::PdfSelectionHandler(QGraphicsView *pdfView, QObject *parent)
    : QObject(parent),
    m_pdfView(pdfView),
    m_document(nullptr),
    m_popplerWrapper(new PopplerWrapper(this)),
    m_selecting(false),
    m_copyShortcut(new QShortcut(QKeySequence::Copy, pdfView)),
    m_currentPage(0),
    m_selectionVisualItem(nullptr),
    m_activePageItem(nullptr),
    m_cursorUpdateTimer(new QTimer(this))
{
    m_pdfView->viewport()->installEventFilter(this);
    connect(m_copyShortcut, &QShortcut::activated, this, &PdfSelectionHandler::copySelectedText);

    m_cursorUpdateTimer->setInterval(100);
    connect(m_cursorUpdateTimer, &QTimer::timeout, this, [this]() {
        if (!m_selecting) {
            QPoint cursorPos = m_pdfView->mapFromGlobal(QCursor::pos());
            updateCursor(cursorPos);
        }
    });
    m_cursorUpdateTimer->start();
    //m_pdfView->viewport()->setCursor(Qt::ArrowCursor);
}

void PdfSelectionHandler::setDocument(Poppler::Document* document) {
    m_document = document;
}

PdfSelectionHandler::~PdfSelectionHandler()
{
    if (m_cursorUpdateTimer) {
        m_cursorUpdateTimer->stop();
    }

    if (m_selectionVisualItem) {
        if (m_selectionVisualItem->scene()) {
            m_selectionVisualItem->scene()->removeItem(m_selectionVisualItem);
        }
        delete m_selectionVisualItem;
        m_selectionVisualItem = nullptr;
    }

    for (auto item : std::as_const(m_highlightItems)) {
        if (item && item->scene()) {
            item->scene()->removeItem(item);
        }
        delete item;
    }
    m_highlightItems.clear();

    m_pdfView->viewport()->removeEventFilter(this);
    delete m_copyShortcut;
}

void PdfSelectionHandler::setCurrentManualPath(const QString &path)
{
    m_currentManualPath = path;
    if (!path.isEmpty()) {
        m_popplerWrapper->loadDocument(path);
    }
}

void PdfSelectionHandler::setCurrentPage(int page) {
    m_currentPage = page;
    m_activePageItem = nullptr;

    if (m_selectionVisualItem) {
        if (m_selectionVisualItem->scene()) {
            m_selectionVisualItem->scene()->removeItem(m_selectionVisualItem);
        }
        delete m_selectionVisualItem;
        m_selectionVisualItem = nullptr;
    }

    for (auto item : std::as_const(m_highlightItems)) {
        if (item && item->scene()) {
            item->scene()->removeItem(item);
        }
        delete item;
    }
    m_highlightItems.clear();
}

void PdfSelectionHandler::clearSelection()
{
    m_selecting = false;
    m_selectedText.clear();
    m_selectionBounds.clear();
    m_selectionRect = QRectF();
    m_activePageItem = nullptr;

    if (m_selectionVisualItem) {
        if (m_selectionVisualItem->scene()) {
            m_selectionVisualItem->scene()->removeItem(m_selectionVisualItem);
        }
        delete m_selectionVisualItem;
        m_selectionVisualItem = nullptr;
    }

    for (auto item : std::as_const(m_highlightItems)) {
        if (item && item->scene()) {
            item->scene()->removeItem(item);
        }
        delete item;
    }
    m_highlightItems.clear();

    m_pdfView->viewport()->setCursor(Qt::ArrowCursor);
}

QGraphicsPixmapItem* PdfSelectionHandler::getCurrentPageItem() const
{
    if (m_selecting && m_activePageItem) {
        return m_activePageItem;
    }

    if (!m_pdfView->scene())
        return nullptr;

    QList<QGraphicsItem*> allItems = m_pdfView->scene()->items(Qt::AscendingOrder);
    QList<QGraphicsPixmapItem*> pixmapItems;

    for (QGraphicsItem *item : std::as_const(allItems)) {
        QGraphicsPixmapItem *pixmapItem = qgraphicsitem_cast<QGraphicsPixmapItem*>(item);
        if (pixmapItem) {
            pixmapItems.append(pixmapItem);
        }
    }

    if (m_currentPage >= 0 && m_currentPage < pixmapItems.size()) {
        return pixmapItems[m_currentPage];
    }

    for (QGraphicsPixmapItem *item : std::as_const(pixmapItems)) {
        if (!item->pixmap().isNull() && item->isVisible()) {
            return item;
        }
    }

    return nullptr;
}

int PdfSelectionHandler::getPageNumberFromPosition(const QPoint &viewportPos) const
{
    return m_currentPage;
}

int PdfSelectionHandler::detectPageFromItem(QGraphicsPixmapItem *targetItem) const
{

    if (!targetItem || !m_pdfView->scene())
        return m_currentPage;

    QList<QGraphicsItem*> allItems = m_pdfView->scene()->items(Qt::AscendingOrder);

    QList<QGraphicsPixmapItem*> pixmapItems;
    for (QGraphicsItem *item : std::as_const(allItems)) {
        QGraphicsPixmapItem *pixmapItem = qgraphicsitem_cast<QGraphicsPixmapItem*>(item);
        if (pixmapItem) {
            pixmapItems.append(pixmapItem);
        }
    }

    for (int i = 0; i < pixmapItems.size(); ++i) {
        if (pixmapItems[i] == targetItem) {
            return i;
        }
    }


    return m_currentPage;
}

bool PdfSelectionHandler::eventFilter(QObject *watched, QEvent *event)
{
    if (watched == m_pdfView->viewport()) {
        switch (event->type()) {
        case QEvent::MouseButtonPress:
            handleMousePressEvent(static_cast<QMouseEvent*>(event));
            return true;
        case QEvent::MouseMove:
            handleMouseMoveEvent(static_cast<QMouseEvent*>(event));
            updateCursor(static_cast<QMouseEvent*>(event)->pos());
            return true;
        case QEvent::MouseButtonRelease:
            if (m_selecting) {
                handleMouseReleaseEvent(static_cast<QMouseEvent*>(event));
                return true;
            }
            break;
        case QEvent::ContextMenu:
            showContextMenu(static_cast<QContextMenuEvent*>(event)->pos());
            return true;
        case QEvent::Resize:
        case QEvent::Paint:
            if (!m_selecting) {
                m_activePageItem = nullptr;
            }
            break;
        default:
            break;
        }
    }
    return QObject::eventFilter(watched, event);
}

void PdfSelectionHandler::handleMousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        QPointF scenePos = m_pdfView->mapToScene(event->pos());
        QGraphicsItem *itemAtPos = m_pdfView->scene()->itemAt(scenePos, QTransform());

        if (!itemAtPos) {
            clearSelection();
            return;
        }

        QGraphicsPixmapItem *clickedItem = qgraphicsitem_cast<QGraphicsPixmapItem*>(itemAtPos);
        if (!clickedItem || clickedItem->pixmap().isNull()) {
            clearSelection();
            return;
        }

        m_activePageItem = clickedItem;

        QList<QGraphicsItem*> allItems = m_pdfView->scene()->items(Qt::AscendingOrder);
        QList<QGraphicsPixmapItem*> visiblePixmaps;
        for (QGraphicsItem *item : std::as_const(allItems)) {
            QGraphicsPixmapItem *pItem = qgraphicsitem_cast<QGraphicsPixmapItem*>(item);
            if (pItem && !pItem->pixmap().isNull() && pItem->isVisible()) {
                visiblePixmaps.append(pItem);
            }
        }

        if (visiblePixmaps.size() > 1) {
            int detectedPage = detectPageFromItem(clickedItem);
            if (detectedPage >= 0 && detectedPage < m_popplerWrapper->pageCount()) {
                m_currentPage = detectedPage;
            }
        }

        QPointF clickPoint = viewportToPage(event->pos());
        if (clickPoint.isNull()) {
            clearSelection();
            return;
        }

        Poppler::Link *link = nullptr;
        if (isPointOnLink(clickPoint, &link)) {
            handleLinkClick(clickPoint);
            return;
        }

        std::unique_ptr<Poppler::Page> popplerPage(m_popplerWrapper->getPage(m_currentPage));
        if (!popplerPage) {
            clearSelection();
            return;
        }

        std::vector<std::unique_ptr<Poppler::TextBox>> textBoxes = popplerPage->textList();

        bool clickedOnText = false;
        bool clickedOnSelectedText = false;
        const qreal MAX_CLICK_DISTANCE = 5.0;

        if (!m_selectionBounds.isEmpty()) {
            for (const QRectF &selectedRect : std::as_const(m_selectionBounds)) {
                if (selectedRect.contains(clickPoint)) {
                    clickedOnSelectedText = true;
                    break;
                }
            }
        }

        for (const auto &boxPtr : textBoxes) {
            QRectF boxRect = boxPtr->boundingBox();
            if (boxRect.contains(clickPoint)) {
                clickedOnText = true;
                break;
            }

            QRectF expandedRect = boxRect.adjusted(-MAX_CLICK_DISTANCE, -MAX_CLICK_DISTANCE,
                                                   MAX_CLICK_DISTANCE, MAX_CLICK_DISTANCE);
            if (expandedRect.contains(clickPoint)) {
                clickedOnText = true;
                break;
            }
        }

        if (!clickedOnText) {
            clearSelection();
            return;
        }

        if (clickedOnSelectedText && !m_selectedText.isEmpty()) {
            return;
        }

        m_startPos = event->pos();
        m_selecting = true;
        m_selectionRect = QRectF(viewportToPage(m_startPos), QSizeF());
        m_selectedText.clear();
        m_selectionBounds.clear();

        if (m_selectionVisualItem) {
            delete m_selectionVisualItem;
            m_selectionVisualItem = nullptr;
        }
        for (auto item : std::as_const(m_highlightItems)) {
            delete item;
        }
        m_highlightItems.clear();

        m_pdfView->viewport()->setCursor(Qt::IBeamCursor);
    }
}

void PdfSelectionHandler::handleMouseMoveEvent(QMouseEvent *event)
{
    if (m_selecting) {
        QPointF movePoint = viewportToPage(event->pos());
        if (!movePoint.isNull()) {
            updateSelectedText();
            updateSelectionVisual();
        }
        m_pdfView->viewport()->setCursor(Qt::IBeamCursor);
    }
}

void PdfSelectionHandler::handleMouseReleaseEvent(QMouseEvent *event)
{
    Q_UNUSED(event);
    if (m_selecting) {
        m_selecting = false;

        updateSelectedText();
        updateSelectionVisual();

        if (m_selectedText.isEmpty()) {
            clearSelection();
        }
        m_activePageItem = nullptr;

        QPoint cursorPos = m_pdfView->mapFromGlobal(QCursor::pos());
        updateCursor(cursorPos);
    }
}

void PdfSelectionHandler::handleLinkClick(const QPointF &pagePoint)
{
    Poppler::Link *link = nullptr;
    if (isPointOnLink(pagePoint, &link)) {
        if (!link) return;
        if (link->linkType() == Poppler::Link::Goto) {
            Poppler::LinkGoto *gotoLink = static_cast<Poppler::LinkGoto*>(link);
            if (gotoLink->isExternal()) {
                qDebug() << "External file link:" << gotoLink->fileName();
            } else {
                const Poppler::LinkDestination &dest = gotoLink->destination();
                int targetPage = dest.pageNumber() - 1;

                emit linkClicked(targetPage);
                emit linkClickedForToc(targetPage);
            }
        }
        else if (link->linkType() == Poppler::Link::Browse) {
            Poppler::LinkBrowse *browseLink = static_cast<Poppler::LinkBrowse*>(link);
            QString url = browseLink->url();

            emit externalLinkClicked(url);
        }

        delete link;
        return;
    }
}

bool PdfSelectionHandler::isPointOnLink(const QPointF &pagePoint, Poppler::Link **outLink)
{
    std::unique_ptr<Poppler::Page> popplerPage(m_popplerWrapper->getPage(m_currentPage));
    if (!popplerPage) {
        return false;
    }

    std::vector<std::unique_ptr<Poppler::Link>> links = popplerPage->links();

    QSizeF pageSize = m_popplerWrapper->getPageSize(m_currentPage);

    for (auto &linkPtr : links) {
        QRectF linkArea = linkPtr->linkArea();

        QRectF actualLinkArea(
            linkArea.x() * pageSize.width(),
            linkArea.y() * pageSize.height(),
            linkArea.width() * pageSize.width(),
            linkArea.height() * pageSize.height()
            );

        if (actualLinkArea.contains(pagePoint)) {
            if (outLink) {
                *outLink = linkPtr.release();
            }
            return true;
        }
    }

    return false;
}

void PdfSelectionHandler::updateCursor(const QPoint &pos)
{
    if (!m_pdfView || !m_pdfView->viewport()) {
        return;
    }

    QGraphicsPixmapItem *pageItem = getCurrentPageItem();
    if (!pageItem || !m_popplerWrapper->isDocumentLoaded()) {
        m_pdfView->viewport()->setCursor(Qt::ArrowCursor);
        return;
    }

    QPointF scenePos = m_pdfView->mapToScene(pos);
    QRectF itemRect = pageItem->sceneBoundingRect();

    if (!itemRect.contains(scenePos)) {
        m_pdfView->viewport()->setCursor(Qt::ArrowCursor);
        return;
    }

    QPointF pagePoint = viewportToPage(pos);
    if (pagePoint.isNull()) {
        m_pdfView->viewport()->setCursor(Qt::ArrowCursor);
        return;
    }

    std::unique_ptr<Poppler::Page> popplerPage(m_popplerWrapper->getPage(m_currentPage));
    if (popplerPage) {
        std::vector<std::unique_ptr<Poppler::Link>> links = popplerPage->links();
        QSizeF pageSize = m_popplerWrapper->getPageSize(m_currentPage);

        for (const auto &linkPtr : links) {
            if (!linkPtr) continue;

            QRectF linkArea = linkPtr->linkArea();

            QRectF actualLinkArea(
                linkArea.x() * pageSize.width(),
                linkArea.y() * pageSize.height(),
                linkArea.width() * pageSize.width(),
                linkArea.height() * pageSize.height()
                );

            if (actualLinkArea.contains(pagePoint)) {
                m_pdfView->viewport()->setCursor(Qt::PointingHandCursor);
                return;
            }
        }
    }

    if (m_selecting) {
        m_pdfView->viewport()->setCursor(Qt::IBeamCursor);
    } else {
        // Always show I-beam over PDF content when not on a link
        m_pdfView->viewport()->setCursor(Qt::IBeamCursor);
    }
}

QPointF PdfSelectionHandler::viewportToPage(const QPoint &point) const
{
    QGraphicsPixmapItem *pageItem = getCurrentPageItem();
    if (!pageItem || !m_popplerWrapper->isDocumentLoaded())
        return QPointF();

    QSizeF pageSize = m_popplerWrapper->getPageSize(m_currentPage);
    if (pageSize.isEmpty())
        return QPointF();

    QPointF scenePoint = m_pdfView->mapToScene(point);
    QRectF itemRect = pageItem->sceneBoundingRect();

    if (!itemRect.contains(scenePoint)) {
        scenePoint.setX(qBound(itemRect.left(), scenePoint.x(), itemRect.right()));
        scenePoint.setY(qBound(itemRect.top(), scenePoint.y(), itemRect.bottom()));
    }

    qreal relativeX = (scenePoint.x() - itemRect.left()) / itemRect.width();
    qreal relativeY = (scenePoint.y() - itemRect.top()) / itemRect.height();

    qreal pageX = relativeX * pageSize.width();
    qreal pageY = relativeY * pageSize.height();

    pageX = qBound(0.0, pageX, pageSize.width());
    pageY = qBound(0.0, pageY, pageSize.height());

    return QPointF(pageX, pageY);
}

QRectF PdfSelectionHandler::viewportToPage(const QRectF &rect) const
{
    return QRectF(viewportToPage(rect.topLeft().toPoint()),
                  viewportToPage(rect.bottomRight().toPoint()));
}

QPointF PdfSelectionHandler::pageToViewport(const QPointF &point) const
{
    QGraphicsPixmapItem *pageItem = getCurrentPageItem();
    if (!pageItem || !m_popplerWrapper->isDocumentLoaded())
        return QPointF();

    QSizeF pageSize = m_popplerWrapper->getPageSize(m_currentPage);
    if (pageSize.isEmpty())
        return QPointF();

    QRectF itemRect = pageItem->sceneBoundingRect();

    qreal relativeX = point.x() / pageSize.width();
    qreal relativeY = point.y() / pageSize.height();

    qreal sceneX = itemRect.left() + relativeX * itemRect.width();
    qreal sceneY = itemRect.top() + relativeY * itemRect.height();

    return m_pdfView->mapFromScene(QPointF(sceneX, sceneY));
}

QRectF PdfSelectionHandler::pageToViewport(const QRectF &rect) const
{
    return QRectF(pageToViewport(rect.topLeft()),
                  pageToViewport(rect.bottomRight()));
}


void PdfSelectionHandler::updateSelectedText()
{
    if (!m_popplerWrapper->isDocumentLoaded())
        return;

    int page = m_currentPage;
    if (page < 0 || page >= m_popplerWrapper->pageCount()) {
        return;
    }

    std::unique_ptr<Poppler::Page> popplerPage(m_popplerWrapper->getPage(page));
    if (!popplerPage) {
        return;
    }

    QPointF startPoint = viewportToPage(m_startPos);
    QPointF endPoint = viewportToPage(m_pdfView->mapFromGlobal(QCursor::pos()));

    if (startPoint.isNull() || endPoint.isNull())
        return;

    std::vector<std::unique_ptr<Poppler::TextBox>> textBoxes = popplerPage->textList();

    // Build character-level structure
    struct Character {
        QChar ch;
        QRectF rect;
        int wordIndex;
        int charIndexInWord;
        qreal y;
        qreal x;
        bool hasSpaceAfter;
    };

    std::vector<Character> characters;

    for (size_t wordIdx = 0; wordIdx < textBoxes.size(); ++wordIdx) {
        const auto &textBox = textBoxes[wordIdx];
        QString text = textBox->text();
        QRectF wordRect = textBox->boundingBox();

        int textLength = text.length();
        if (textLength == 0) continue;

        qreal charWidth = wordRect.width() / textLength;

        for (int charIdx = 0; charIdx < textLength; ++charIdx) {
            Character charData;
            charData.ch = text[charIdx];
            charData.wordIndex = wordIdx;
            charData.charIndexInWord = charIdx;
            charData.hasSpaceAfter = (charIdx == textLength - 1) && textBox->hasSpaceAfter();

            qreal charLeft = wordRect.left() + (charIdx * charWidth);

            charData.rect = QRectF(
                charLeft,
                wordRect.top(),
                charWidth,
                wordRect.height()
                );

            charData.y = wordRect.top();
            charData.x = charLeft;

            characters.push_back(charData);
        }
    }

    if (characters.empty())
        return;

    // Sort characters by position (top to bottom, left to right)
    std::sort(characters.begin(), characters.end(),
              [](const Character &a, const Character &b) {
                  if (std::abs(a.y - b.y) < 5.0) {
                      return a.x < b.x;
                  }
                  return a.y < b.y;
              });

    // Find start and end character indices
    int startIdx = -1;
    int endIdx = -1;
    qreal minStartDist = std::numeric_limits<qreal>::max();
    qreal minEndDist = std::numeric_limits<qreal>::max();

    const qreal MAX_SELECTION_DISTANCE = 20.0;

    for (size_t i = 0; i < characters.size(); ++i) {
        const QRectF &charRect = characters[i].rect;

        // Check start point
        if (charRect.contains(startPoint)) {
            startIdx = i;
            minStartDist = 0;
        } else {
            QPointF closestPoint(
                qBound(charRect.left(), startPoint.x(), charRect.right()),
                qBound(charRect.top(), startPoint.y(), charRect.bottom())
                );
            qreal startDist = QLineF(closestPoint, startPoint).length();

            if (startDist < minStartDist && startDist < MAX_SELECTION_DISTANCE) {
                minStartDist = startDist;
                startIdx = i;
            }
        }

        // Check end point
        if (charRect.contains(endPoint)) {
            endIdx = i;
            minEndDist = 0;
        } else {
            QPointF closestPoint(
                qBound(charRect.left(), endPoint.x(), charRect.right()),
                qBound(charRect.top(), endPoint.y(), charRect.bottom())
                );
            qreal endDist = QLineF(closestPoint, endPoint).length();

            if (endDist < minEndDist && endDist < MAX_SELECTION_DISTANCE) {
                minEndDist = endDist;
                endIdx = i;
            }
        }
    }

    if (startIdx == -1 || endIdx == -1)
        return;

    if (minStartDist > MAX_SELECTION_DISTANCE || minEndDist > MAX_SELECTION_DISTANCE)
        return;

    if (startIdx > endIdx) {
        std::swap(startIdx, endIdx);
    }

    // Build selected text and bounds
    QString selectedText;
    m_selectionBounds.clear();

    qreal lastBottomY = -1.0;

    for (int i = startIdx; i <= endIdx; ++i) {
        const Character &charData = characters[i];

        if (!selectedText.isEmpty()) {
            qreal currentTopY = charData.y;
            if (lastBottomY > 0 && currentTopY > lastBottomY + charData.rect.height() * 0.3) {
                selectedText += "\n";
            }
            else if (i > startIdx && characters[i-1].hasSpaceAfter) {
                selectedText += " ";
            }
        }

        selectedText += charData.ch;
        lastBottomY = charData.rect.bottom();
        m_selectionBounds.append(charData.rect);
    }

    m_selectedText = selectedText.trimmed();
}

void PdfSelectionHandler::updateSelectionVisual()
{
    for (auto item : std::as_const(m_highlightItems)) {
        if (item && item->scene()) {
            item->scene()->removeItem(item);
        }
        delete item;
    }
    m_highlightItems.clear();

    if (m_selectionVisualItem) {
        if (m_selectionVisualItem->scene()) {
            m_selectionVisualItem->scene()->removeItem(m_selectionVisualItem);
        }
        delete m_selectionVisualItem;
        m_selectionVisualItem = nullptr;
    }

    QGraphicsPixmapItem *pageItem = getCurrentPageItem();
    if (!pageItem || !pageItem->scene() || !m_popplerWrapper->isDocumentLoaded()) {
        return;
    }

    QSizeF pageSize = m_popplerWrapper->getPageSize(m_currentPage);
    if (pageSize.isEmpty()) {
        return;
    }

    QRectF itemRect = pageItem->sceneBoundingRect();
    if (!itemRect.isValid() || itemRect.isEmpty()) {
        return;
    }

    if (!m_selectionBounds.isEmpty()) {
        // Group character rectangles by line
        QMap<qreal, QList<QRectF>> lineGroups;

        for (const QRectF &docRect : std::as_const(m_selectionBounds)) {
            qreal lineY = qRound(docRect.top() / 2.0) * 2.0;
            lineGroups[lineY].append(docRect);
        }

        // For each line, merge adjacent characters
        for (auto it = lineGroups.begin(); it != lineGroups.end(); ++it) {
            QList<QRectF> &rects = it.value();

            std::sort(rects.begin(), rects.end(), [](const QRectF &a, const QRectF &b) {
                return a.left() < b.left();
            });

            QRectF mergedRect = rects.first();

            for (int i = 0; i < rects.size(); ++i) {
                const QRectF &currentRect = rects[i];

                qreal gap = currentRect.left() - mergedRect.right();
                qreal avgHeight = (currentRect.height() + mergedRect.height()) / 2.0;

                // Merge if gap is small (characters close together)
                if (gap < avgHeight * 0.5) {
                    mergedRect = mergedRect.united(currentRect);
                } else {
                    // Draw current merged rect
                    drawHighlightRect(mergedRect, pageSize, itemRect, pageItem);
                    // Start new merged rect
                    mergedRect = currentRect;
                }
            }

            // Draw final merged rect for this line
            drawHighlightRect(mergedRect, pageSize, itemRect, pageItem);
        }
    }
}

void PdfSelectionHandler::drawHighlightRect(const QRectF &docRect, const QSizeF &pageSize,
                                            const QRectF &itemRect, QGraphicsPixmapItem *pageItem)
{
    qreal relativeX = docRect.x() / pageSize.width();
    qreal relativeY = docRect.y() / pageSize.height();
    qreal relativeW = docRect.width() / pageSize.width();
    qreal relativeH = docRect.height() / pageSize.height();

    qreal sceneX = itemRect.left() + relativeX * itemRect.width();
    qreal sceneY = itemRect.top() + relativeY * itemRect.height();
    qreal sceneWidth = relativeW * itemRect.width();
    qreal sceneHeight = relativeH * itemRect.height();

    QGraphicsRectItem *highlightItem = new QGraphicsRectItem(sceneX, sceneY, sceneWidth, sceneHeight);
    highlightItem->setPen(Qt::NoPen);
    highlightItem->setBrush(QColor(100, 180, 255, 100));
    highlightItem->setZValue(999);

    pageItem->scene()->addItem(highlightItem);
    m_highlightItems.append(highlightItem);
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
        m_selectionBounds.clear();
        updateSelectionVisual();
    }
}
