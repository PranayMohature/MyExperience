#ifndef POPPLERRENDERER_H
#define POPPLERRENDERER_H

#include <QObject>
#include <poppler-qt6.h>
#include <QImage>
#include <memory>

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

signals:
    void documentLoaded(bool success);
    void pageRendered(int pageNumber, const QImage &image);

private:
    std::unique_ptr<Poppler::Document> m_document;
    QString m_currentPath;
};

#endif // POPPLERRENDERER_H
