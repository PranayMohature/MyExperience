#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QStandardItemModel>
#include "employee.h"

namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void addUser();
    void removeUser();
    void filterUsers();
    void importJson();
    void exportJson();

private:
    Ui::MainWindow *ui;
    QStandardItemModel *model;
    EmployeeManager *manager;
};

#endif // MAINWINDOW_H
