#include "PopplerWrapper.h"
#include <QImage>

PopplerWrapper::PopplerWrapper(QObject *parent) : QObject(parent), m_document(nullptr) {}

PopplerWrapper::~PopplerWrapper()
{
    closeDocument();
}

bool PopplerWrapper::loadDocument(const QString &filePath)
{
    closeDocument();
    std::unique_ptr<Poppler::Document> doc(Poppler::Document::load(filePath));
    if (doc) {
        m_document = doc.release(); // Transfer ownership
        m_document->setRenderHint(Poppler::Document::Antialiasing, true);
        m_document->setRenderHint(Poppler::Document::TextAntialiasing, true);
        m_document->setRenderHint(Poppler::Document::TextHinting, true);
        m_document->setRenderHint(Poppler::Document::ThinLineSolid, true);

        return true;
    }
    return false;
}

void PopplerWrapper::closeDocument()
{
    if (m_document) {
        delete m_document;
        m_document = nullptr;
    }
}

int PopplerWrapper::pageCount() const
{
    return m_document ? m_document->numPages() : 0;
}

QSizeF PopplerWrapper::getPageSize(int page) const
{
    if (!isDocumentLoaded() || page < 0 || page >= pageCount())
        return QSizeF();

    std::unique_ptr<Poppler::Page> popplerPage(m_document->page(page));
    return popplerPage ? popplerPage->pageSizeF() : QSizeF();
}

std::unique_ptr<Poppler::Page> PopplerWrapper::getPage(int page) const
{
    if (!isDocumentLoaded() || page < 0 || page >= pageCount())
        return nullptr;

    return std::unique_ptr<Poppler::Page>(m_document->page(page));
}

QList<QRectF> PopplerWrapper::searchText(int pageNumber, const QString &text)
{
    QList<QRectF> results;
    if (!m_document || pageNumber < 0 || pageNumber >= m_document->numPages())
        return results;

    std::unique_ptr<Poppler::Page> page(m_document->page(pageNumber));
    if (!page)
        return results;

    return page->search(text, Poppler::Page::IgnoreCase);
}

QString PopplerWrapper::getText(int pageNumber, const QRectF &rect)
{
    if (!m_document || pageNumber < 0 || pageNumber >= m_document->numPages())
        return QString();

    std::unique_ptr<Poppler::Page> page(m_document->page(pageNumber));
    if (!page)
        return QString();

    return page->text(rect);
}

bool PopplerWrapper::isDocumentLoaded() const
{
    return m_document != nullptr;
}
