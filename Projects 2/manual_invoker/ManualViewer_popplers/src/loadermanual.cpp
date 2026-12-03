#include "loadermanual.h"
#include <QMessageBox>
#include <QFile>
#include <QDebug>
#include <QDir>

Loadermanual::Loadermanual(QMenu *manualMenu, QObject *parent)
    : QObject{parent}, m_manualMenu(manualMenu)
{}

void Loadermanual::clearMenu()
{
    if (m_manualMenu) {
        m_manualMenu->clear();
    }
}

void Loadermanual::refreshMenu(const QJsonArray &manuals, const QString &language)
{
    if (!m_manualMenu) return;

    clearMenu();
    m_currentLanguage = language;

    for (const QJsonValue &value : manuals) {
        QJsonObject manual = value.toObject();

        if (manual["language"].toString() == language) {
            QString fullPath = QDir(QCoreApplication::applicationDirPath())
            .filePath(manual["path"].toString());

            QFileInfo fileInfo(fullPath);
            QString fileName = fileInfo.fileName();
            fileName = fileName.replace(".pdf", "", Qt::CaseInsensitive);

            int bookId = manual["bookid"].toInt();

            QAction *action = m_manualMenu->addAction(fileName);
            action->setData(fullPath);
            action->setProperty("bookId", bookId);
            action->setProperty("manualInfo", QVariant::fromValue(manual));

            action->setProperty("manualName", fileName);
            action->setProperty("manualPath", fullPath);
        }
    }

    if (m_manualMenu->isEmpty()) {
        QAction *placeholderAction = m_manualMenu->addAction(tr("No manuals available"));
        placeholderAction->setEnabled(false);
    }
}

void Loadermanual::loadFromJson(const QString &jsonPath, const QString &language)
{
    if (!m_manualMenu) return;

    m_currentJsonPath = jsonPath;
    m_currentLanguage = language;

    QFile file(jsonPath);
    if (!file.open(QIODevice::ReadOnly)) {
        qWarning() << "Cannot open JSON file:" << jsonPath;
        clearMenu();

        QAction *errorAction = m_manualMenu->addAction(tr("No manuals found"));
        errorAction->setEnabled(false);
        return;
    }

    QJsonDocument doc = QJsonDocument::fromJson(file.readAll());
    if (doc.isNull()) {
        qWarning() << "Invalid JSON format in:" << jsonPath;
        clearMenu();

        QAction *errorAction = m_manualMenu->addAction(tr("Invalid JSON format"));
        errorAction->setEnabled(false);
        return;
    }

    m_manuals = doc.object().value("manual_list").toArray();

    refreshMenu(m_manuals, language);
}

void Loadermanual::call_loadManuals(const QString &language)
{
    if (!m_manualMenu) return;
    m_manualMenu->clear();

    QString jsonPath = QCoreApplication::applicationDirPath() + "/manuals.json";

    // Load JSON
    QFile file(jsonPath);
    if (!file.open(QIODevice::ReadOnly)) {
        QMessageBox::critical(nullptr, tr("Error"),
                              tr("Failed to load manuals. File not found or cannot be opened at: %1").arg(jsonPath));
        return;
    }

    QJsonDocument doc = QJsonDocument::fromJson(file.readAll());
    if (doc.isNull() || !doc.isObject()) {
        QMessageBox::critical(nullptr, tr("Error"), tr("Failed to parse JSON file. Invalid format."));
        return;
    }

    m_manuals = doc.object().value("manual_list").toArray();
    refreshMenu(m_manuals, language);
}
