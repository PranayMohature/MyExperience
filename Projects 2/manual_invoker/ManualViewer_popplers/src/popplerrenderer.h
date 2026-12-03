#ifndef POPPLERRENDERER_H
#define POPPLERRENDERER_H

#include <QObject>
#include <QImage>
#include <QSizeF>
#include <memory>
#include <poppler-qt6.h>

class PopplerRenderer : public QObject
{
    Q_OBJECT
public:
    explicit PopplerRenderer(QObject *parent = nullptr);
    ~PopplerRenderer();

    bool loadDocument(const QString &filePath);
    QImage renderPage(int pageNumber, double scaleFactor);
    int pageCount() const;
    QString documentTitle() const;
    void closeDocument();
    bool isDocumentLoaded() const;
    QSizeF getPageSize(int pageNumber) const;
    void renderPagesInBackground(int startPage, int endPage, double scaleFactor);

    // High DPI methods
    void setDevicePixelRatio(qreal ratio);
    qreal devicePixelRatio() const;
    QImage renderPageWithHighDpi(int pageNumber, double scaleFactor, qreal devicePixelRatio);


signals:
    void pageRendered(int page, const QImage &image);
    void documentLoaded(bool success);
    void renderingFinished();

private:
    std::unique_ptr<Poppler::Document> m_document;
    QString m_currentPath;
    qreal m_devicePixelRatio;
};

#endif // POPPLERRENDERER_H
