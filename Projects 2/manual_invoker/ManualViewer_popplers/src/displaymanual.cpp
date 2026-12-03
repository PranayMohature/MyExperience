#include "displaymanual.h"
#include <QFile>
#include <QUrl>
#include <QDebug>
#include <QCoreApplication>
#include <QJsonArray>

DisplayManual::DisplayManual(QPdfDocument *document, QObject *parent)
    : QObject(parent), m_document(document)
{
}

void DisplayManual::setMaps(const QMap<int, QString> &langMap, const QMap<int, QJsonObject> &manualMap)
{
    m_langMap = langMap;
    m_manualMap = manualMap;
}

bool DisplayManual::displayManual(int langtype, int bookid, int index)
{
    if (!m_langMap.contains(langtype)) {
        emit manualDisplayFailed(tr("Invalid language type"));
        return false;
    }

    if (!m_manualMap.contains(bookid)) {
        emit manualDisplayFailed(tr("Book ID not found"));
        return false;
    }

    QJsonObject manual = m_manualMap[bookid];
    QString expectedLang = m_langMap[langtype];
    if (manual["language"].toString() != expectedLang) {
        emit manualDisplayFailed(tr("Language mismatch for book"));
        return false;
    }

    QString fullPath = QCoreApplication::applicationDirPath() + "/" + manual["path"].toString();
    if (!QFile::exists(fullPath)) {
        emit manualDisplayFailed(tr("PDF not found"));
        return false;
    }

    if (index >= 0) {
        QJsonArray chapters = manual["chapters"].toArray();
        if (index < chapters.size()) {
            emit navigateToChapter(chapters[index].toString());
        } else {
            emit navigateToPage(qMin(index, m_document->pageCount() - 1));
        }
    }

    emit manualDisplayed(bookid);
    return true;
}
