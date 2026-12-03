#ifndef PDFANALYZER_H
#define PDFANALYZER_H

#include <QPdfDocument>
#include <QPdfBookmarkModel>
#include <QObject>
#include <QJsonObject>
#include <QJsonArray>
#include <QFileInfo>
#include <QCoreApplication>
#include <QJsonDocument>
#include <QDir>


class PdfAnalyzer : public QObject
{
    Q_OBJECT
public:
    explicit PdfAnalyzer(QObject *parent = nullptr);
    bool generateManualsJson(const QString &pdfFolder, const QString &outputFile);

    QJsonObject analyzePdf(const QString &filePath);

private:
    QPdfDocument *m_document;
    QVector<QPair<QString, int>> extractChapters();
    QString detectLanguage(const QString &filePath);
};

#endif // PDFANALYZER_H
