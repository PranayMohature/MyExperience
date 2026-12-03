#ifndef POPPLERWRAPPER_H
#define POPPLERWRAPPER_H

#include <QObject>
#include <poppler-qt6.h>

class PopplerWrapper : public QObject
{
    Q_OBJECT
public:
    explicit PopplerWrapper(QObject *parent = nullptr);
    ~PopplerWrapper();

    bool loadDocument(const QString &filePath);
    void closeDocument();
    int pageCount() const;
    QString getText(int pageNumber, const QRectF &rect);
    QList<QRectF> searchText(int pageNumber, const QString &text);
    bool isDocumentLoaded() const;
    QSizeF getPageSize(int page) const;
    std::unique_ptr<Poppler::Page> getPage(int page) const;

private:
    Poppler::Document *m_document;
};

#endif //POPPLERWRAPPER_H
