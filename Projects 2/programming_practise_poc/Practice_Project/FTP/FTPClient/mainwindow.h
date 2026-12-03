#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "ftpclient.h"

namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_btnConnect_clicked();
    void on_btnSelectFiles_clicked();
    void on_btnSendFiles_clicked();
    void updateProgress(int progress);
    void showError(QString error);
    void showSuccess();

private:
    Ui::MainWindow *ui;
    FTPClient *ftpClient;
};

#endif // MAINWINDOW_H
