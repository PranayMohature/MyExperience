#include "popplerrenderer.h"
#include <QDebug>
#include <QCoreApplication>
#include <QGuiApplication>
#include <QScreen>


PopplerRenderer::PopplerRenderer(QObject *parent) : QObject(parent), m_devicePixelRatio(1.0)
{
    if (QGuiApplication::primaryScreen()) {
        m_devicePixelRatio = QGuiApplication::primaryScreen()->devicePixelRatio();
    }
}

PopplerRenderer::~PopplerRenderer()
{
    closeDocument();
}

bool PopplerRenderer::loadDocument(const QString &filePath)
{
    closeDocument();
    m_currentPath = filePath;

    m_document = Poppler::Document::load(filePath);
    if (!m_document || m_document->isLocked()) {
        closeDocument();
        return false;
    }

    m_document->setRenderHint(Poppler::Document::Antialiasing, true);
    m_document->setRenderHint(Poppler::Document::TextAntialiasing, true);
    m_document->setRenderHint(Poppler::Document::TextHinting, true);
    m_document->setRenderHint(Poppler::Document::TextSlightHinting, true);
    m_document->setRenderHint(Poppler::Document::ThinLineSolid, true);


    emit documentLoaded(true);
    return true;
}

QImage PopplerRenderer::renderPage(int pageNumber, double scaleFactor)
{
    return renderPageWithHighDpi(pageNumber, scaleFactor, m_devicePixelRatio);
}


QImage PopplerRenderer::renderPageWithHighDpi(int pageNumber, double scaleFactor, qreal devicePixelRatio)
{
    if (!m_document || pageNumber < 0 || pageNumber >= m_document->numPages()) {
        return QImage();
    }

    std::unique_ptr<Poppler::Page> page(m_document->page(pageNumber));
    if (!page) {
        return QImage();
    }

    const double baseDpi = 72.0;
    qreal effectiveScaleFactor = scaleFactor * devicePixelRatio;

    const double renderDpi = baseDpi * effectiveScaleFactor;
    QImage image = page->renderToImage(renderDpi, renderDpi, -1, -1, -1, -1);

    if (image.isNull()) {
        qWarning() << "Failed to render page" << pageNumber;
        return QImage();
    }

    if (image.format() != QImage::Format_ARGB32_Premultiplied) {
        image = image.convertToFormat(QImage::Format_ARGB32_Premultiplied);
    }

    image.setDevicePixelRatio(devicePixelRatio);

    if (devicePixelRatio > 1.0 && scaleFactor < 1.0) {
        QSizeF pageSize = page->pageSizeF();
        QSize targetSize = (pageSize * scaleFactor).toSize();
        if (image.size().width() > targetSize.width() * 2) {
            image = image.scaled(targetSize, Qt::KeepAspectRatio, Qt::SmoothTransformation);
            image.setDevicePixelRatio(1.0); // Reset after scaling
        }
    }

    emit pageRendered(pageNumber, image);
    return image;
}

void PopplerRenderer::renderPagesInBackground(int startPage, int endPage, double scaleFactor)
{
    if (!m_document) {
        emit renderingFinished();
        return;
    }

    int totalPages = m_document->numPages();
    startPage = qMax(0, startPage);
    endPage = qMin(totalPages - 1, endPage);

    for (int page = startPage; page <= endPage; ++page) {
        QImage pageImage = renderPage(page, scaleFactor);
        if (!pageImage.isNull()) {
            emit pageRendered(page, pageImage);
        }

        if (page % 5 == 0) {
            QCoreApplication::processEvents();
        }
    }

    emit renderingFinished();
}


QSizeF PopplerRenderer::getPageSize(int pageNumber) const
{
    if (!m_document || pageNumber < 0 || pageNumber >= m_document->numPages()) {
        return QSizeF();
    }

    std::unique_ptr<Poppler::Page> page(m_document->page(pageNumber));
    if (!page) {
        return QSizeF();
    }

    return page->pageSizeF();
}


int PopplerRenderer::pageCount() const
{
    return m_document ? m_document->numPages() : 0;
}

QString PopplerRenderer::documentTitle() const
{
    return m_document ? m_document->title() : QString();
}

void PopplerRenderer::closeDocument()
{
    m_document.reset();
    m_currentPath.clear();
}

bool PopplerRenderer::isDocumentLoaded() const
{
    return m_document != nullptr;
}

void PopplerRenderer::setDevicePixelRatio(qreal ratio)
{
    if (ratio > 0) {
        m_devicePixelRatio = ratio;
    }
}

qreal PopplerRenderer::devicePixelRatio() const
{
    return m_devicePixelRatio;
}

