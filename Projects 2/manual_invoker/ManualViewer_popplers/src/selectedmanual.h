#ifndef SELECTEDMANUAL_H
#define SELECTEDMANUAL_H

#include <QObject>
#include <QFile>
#include <QAction>
#include <QUrl>
#include <QMessageBox>

class MainWindow;

class SelectedManual : public QObject
{
    Q_OBJECT
public:
    explicit SelectedManual(MainWindow* mainWindow, QObject *parent = nullptr);

    void handleManualSelection(QAction *action);

signals:
    void manualSelected(const QUrl &fileUrl);

private:
    MainWindow* m_mainWindow;
};

#endif // SELECTEDMANUAL_H
