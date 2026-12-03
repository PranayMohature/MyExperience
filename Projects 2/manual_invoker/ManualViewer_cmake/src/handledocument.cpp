#include "handledocument.h"
#include "mainwindow.h"
#include <QFileInfo>
#include <QMessageBox>

HandleDocument::HandleDocument(MainWindow *mainWindow,QPdfDocument *document, QObject *parent)
    : QObject{parent},m_mainWindow(mainWindow),m_document(document)
{}

bool HandleDocument::Call_openDocument(const QUrl &docLocation)
{
    if (docLocation.isLocalFile()) {
        QString filePath = docLocation.toLocalFile();
        if (m_document->load(filePath) != QPdfDocument::Error::None) {
            QMessageBox::critical(m_mainWindow, tr("Error"), tr("Failed to load PDF."));
            return false;
        }

        m_currentManualName = QFileInfo(filePath).baseName();
        QString title = m_document->metaData(QPdfDocument::MetaDataField::Title).toString();
        if (!title.isEmpty()) {
            m_currentManualName = title;
        }
        return true;
    }
    return false;
}

