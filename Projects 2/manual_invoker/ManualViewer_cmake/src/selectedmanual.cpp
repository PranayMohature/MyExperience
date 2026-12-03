#include "selectedmanual.h"
#include "mainwindow.h"

SelectedManual::SelectedManual(MainWindow* mainWindow, QObject *parent)
    : QObject(parent), m_mainWindow(mainWindow)
{
}

void SelectedManual::handleManualSelection(QAction *action)
{
    if (!action) return;

    QString path = action->data().toString();
    if (path.isEmpty()) {
        QMessageBox::warning(nullptr, tr("Error"), tr("No PDF path found."));
        return;
    }

    if (!QFile::exists(path)) {
        QMessageBox::warning(nullptr, tr("Error"), tr("The selected PDF does not exist."));
        return;
    }

    emit manualSelected(QUrl::fromLocalFile(path));
}
