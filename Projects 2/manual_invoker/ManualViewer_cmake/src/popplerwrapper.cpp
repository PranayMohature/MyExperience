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

QString PopplerWrapper::getText(int pageNumber, const QRectF &rect)
{
    if (!m_document || pageNumber < 0 || pageNumber >= pageCount())
        return QString();

    std::unique_ptr<Poppler::Page> page(m_document->page(pageNumber));
    if (!page)
        return QString();

    return page->text(rect);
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

bool PopplerWrapper::isDocumentLoaded() const
{
    return m_document != nullptr;
}
