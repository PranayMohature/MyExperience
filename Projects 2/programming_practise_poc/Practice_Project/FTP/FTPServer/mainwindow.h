#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "ftpserver.h"

namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_btnStartServer_clicked();
    void on_btnSetRootDir_clicked();
    void showClientConnected(QString client);
    void showFileReceived(QString file);
    void showError(QString error);

private:
    Ui::MainWindow *ui;
    FTPServer *ftpServer;
};

#endif // MAINWINDOW_H
