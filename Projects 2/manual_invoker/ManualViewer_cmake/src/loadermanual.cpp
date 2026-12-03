#include "loadermanual.h"
#include <QMessageBox>
#include <QFile>
#include <QDebug>
#include <QDir>

Loadermanual::Loadermanual(QMenu *manualMenu, QObject *parent)
    :QObject{parent},m_manualMenu(manualMenu)
{}

void Loadermanual::loadFromJson(const QString &jsonPath, const QString &language)
{
    if (!m_manualMenu) return;
    m_manualMenu->clear();

    QFile file(jsonPath);
    if (!file.open(QIODevice::ReadOnly)) {
        qWarning() << "Currently no manuals present.";
        return;
    }

    QJsonDocument doc = QJsonDocument::fromJson(file.readAll());
    if (doc.isNull()) {
        qWarning() << "Invalid JSON format in:" << jsonPath;
        return;
    }

    m_manuals = doc.object()["manual_list"].toArray();

    for (const QJsonValue &value : std::as_const(m_manuals)) {
        QJsonObject manual = value.toObject();
        if (manual["language"].toString() == language) {
            QString fullPath = QDir(QCoreApplication::applicationDirPath())
            .filePath(manual["path"].toString());

            QFileInfo fileInfo(fullPath);
            QString fileName = fileInfo.fileName();

            fileName = fileName.replace(".pdf", "", Qt::CaseInsensitive);

            QAction *action = m_manualMenu->addAction(fileName);  // Uses filename
            action->setData(fullPath);
        }
    }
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

    QJsonArray manuals = doc.object()["manual_list"].toArray();

    for (const QJsonValue &value : std::as_const(manuals)) {
        QJsonObject manual = value.toObject();
        if (manual["language"].toString() == language) {
            QString fullPath = QDir(QCoreApplication::applicationDirPath())
            .filePath(manual["path"].toString());

            if (!QFile::exists(fullPath)) {
                qDebug() << "File does not exist:" << fullPath;
                continue;
            }

            QFileInfo fileInfo(fullPath);
            QString fileName = fileInfo.fileName();

            fileName = fileName.replace(".pdf", "", Qt::CaseInsensitive);

            QAction *action = m_manualMenu->addAction(fileName);
            action->setData(fullPath);
        }
    }
}


