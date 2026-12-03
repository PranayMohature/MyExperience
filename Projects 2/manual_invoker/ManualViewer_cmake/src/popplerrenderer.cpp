#include "popplerrenderer.h"
#include <QDebug>

PopplerRenderer::PopplerRenderer(QObject *parent) : QObject(parent)
{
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

    emit documentLoaded(true);
    return true;
}

QImage PopplerRenderer::renderPage(int pageNumber, double scaleFactor)
{
    if (!m_document || pageNumber < 0 || pageNumber >= m_document->numPages()) {
        return QImage();
    }

    std::unique_ptr<Poppler::Page> page(m_document->page(pageNumber));
    if (!page) {
        return QImage();
    }

    const double dpi = 96.0 * scaleFactor;
    QImage image = page->renderToImage(dpi, dpi);
    if (image.isNull()) {
        qWarning() << "Failed to render page" << pageNumber;
        return QImage();
    }

    emit pageRendered(pageNumber, image);
    return image;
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
