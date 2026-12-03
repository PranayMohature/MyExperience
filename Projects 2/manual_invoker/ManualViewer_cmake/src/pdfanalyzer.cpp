#include "pdfanalyzer.h"
#include <QDebug>
#include <QStack>

PdfAnalyzer::PdfAnalyzer(QObject *parent) : QObject(parent), m_document(new QPdfDocument(this))
{
}

bool PdfAnalyzer::generateManualsJson(const QString &pdfFolder, const QString &outputFile)
{
    qDebug()<<"Started Parsing...";
    QDir dir(pdfFolder);
    if (!dir.exists()) {
        qWarning() << "Directory does not exist:" << pdfFolder;
        return false;
    }

    QJsonObject root;
    root["relative_path"] = QDir::current().relativeFilePath(pdfFolder);

    QJsonArray manualList;

    QStringList langDirs = dir.entryList(QDir::Dirs | QDir::NoDotAndDotDot);

    for (const QString &lang : std::as_const(langDirs)) {
        QDir langDir(dir.filePath(lang));
        QStringList pdfFiles = langDir.entryList({"*.pdf"}, QDir::Files);

        for (const QString &pdfFile : std::as_const(pdfFiles)) {
            QString fullPath = langDir.filePath(pdfFile);

            QJsonObject manualInfo = analyzePdf(fullPath);
            if (!manualInfo.isEmpty()) {

                QString baseName = QFileInfo(pdfFile).baseName();
                QString prefix = baseName.left(2);
                bool ok;
                int bookId = prefix.toInt(&ok);
                if (!ok) {

                    bookId = baseName.section('_', 0, 0).toInt();
                }
                manualInfo["bookid"] = bookId;

                manualList.append(manualInfo);
            }
        }
    }

    root["manual_list"] = manualList;

    // Save to JSON file
    QFile file(outputFile);
    if (!file.open(QIODevice::WriteOnly)) {
        qWarning() << "Failed to open output file:" << outputFile;
        return false;
    }

    QJsonDocument doc(root);
    file.write(doc.toJson());
    file.close();
    return true;
}

QJsonObject PdfAnalyzer::analyzePdf(const QString &filePath)
{
    QJsonObject result;

    if (m_document->load(filePath) != QPdfDocument::Error::None) {
        qWarning() << "Failed to load PDF:" << filePath;
        return result;
    }

    QString fileName = QFileInfo(filePath).baseName();
    QString relativePath = QDir(QCoreApplication::applicationDirPath()).relativeFilePath(filePath);

    result["manual_name"] = fileName;
    result["path"] = relativePath;
    result["language"] = detectLanguage(filePath);

    QJsonArray chaptersArray;
    QVector<QPair<QString, int>> chapters = extractChapters();

    int currentChapter = 0;
    int currentSubIndex = 0;
    QString prevPrefix;

    for (int i = 0; i < chapters.size(); ++i) {
        QJsonObject chapterObj;
        chapterObj["index"] = i;
        chapterObj["title"] = chapters[i].first;
        chapterObj["page"] = chapters[i].second;
        QString title = chapters[i].first;

        if (title.startsWith("第") && title.contains("章")) {
            currentChapter++;
            currentSubIndex = 0;
            prevPrefix = title.split(" ").first();
        }
        else if (title.contains(QRegularExpression("^Chapter \\d+"))) {
            currentChapter++;
            currentSubIndex = 0;
            prevPrefix = title.split(" ").first();
        }
        else if (title.contains(QRegularExpression("^\\d+-\\d+"))) {
            QString currentPrefix = title.split(" ").first().split("-").first();
            if (currentPrefix != prevPrefix) {
                currentChapter++;
                currentSubIndex = 0;
                prevPrefix = currentPrefix;
            } else {
                currentSubIndex++;
            }
        } else {
            currentSubIndex++;
        }

        chapterObj["chapter"] = currentChapter;
        chapterObj["sub_index"] = currentSubIndex;

        chaptersArray.append(chapterObj);
    }

    result["chapters"] = chaptersArray;
    m_document->close();
    return result;
}

QString PdfAnalyzer::detectLanguage(const QString &filePath)
{
    if (filePath.contains("/cht/")) return "cht";
    if (filePath.contains("/chs/")) return "chs";
    if (filePath.contains("/eng/") || filePath.contains("/en/")) return "eng";
    if (filePath.contains("/jp/")) return "jp";
    return "eng";
}

QVector<QPair<QString, int>> PdfAnalyzer::extractChapters()
{
    QVector<QPair<QString, int>> chapters;
    QPdfBookmarkModel bookmarkModel;
    bookmarkModel.setDocument(m_document);

    struct ChapterInfo {
        int chapter;
        int subIndex;
    };
    QStack<ChapterInfo> chapterStack;
    chapterStack.push({0, 0});

    std::function<void(const QModelIndex&)> extractBookmarks;
    extractBookmarks = [&](const QModelIndex &parent) {
        for (int i = 0; i < bookmarkModel.rowCount(parent); i++) {
            QModelIndex index = bookmarkModel.index(i, 0, parent);
            QString title = bookmarkModel.data(index, Qt::DisplayRole).toString();
            QVariant pageVariant = index.data(int(QPdfBookmarkModel::Role::Page));
            int page = -1;
            if (pageVariant.isValid()) {
                page = pageVariant.toInt();
            }
            if (!title.isEmpty() && page >= 0) {
                if (!parent.isValid()) {
                    chapterStack.push({chapterStack.top().chapter + 1, 0});
                } else {
                    chapterStack.top().subIndex++;
                }
                chapters.append(qMakePair(title, page + 1));
            }
            if (bookmarkModel.hasChildren(index)) {
                extractBookmarks(index);
            }
            if (!parent.isValid()) {
                chapterStack.pop();
            }
        }
    };
    extractBookmarks(QModelIndex());

    if (chapters.isEmpty()) {
        // Fallback to text if no bookmarks found
        for (int i = 0; i < qMin(20, m_document->pageCount()); i++) {
            QPdfSelection textSelection = m_document->getAllText(i);
            QString text = textSelection.text();
            QString simplifiedText = text.simplified();
            QStringList lines = simplifiedText.split('\n');

            for (const QString &line : std::as_const(lines)) {
                QString simplifiedLine = line.simplified();
                if ((simplifiedLine.length() > 5 && simplifiedLine.length() < 150) &&
                    (simplifiedLine.contains("Chapter") ||
                     simplifiedLine.contains("CHAPTER") ||
                     simplifiedLine.startsWith("第") ||
                     simplifiedLine.contains("目录") ||
                     simplifiedLine.contains("目錄") ||
                     (simplifiedLine.count(' ') < 5 &&
                      (simplifiedLine.toUpper() == simplifiedLine ||
                       simplifiedLine.endsWith(":"))))) {
                    chapters.append(qMakePair(simplifiedLine, i + 1));
                }
            }
        }
    }

    return chapters;
}
