#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "ManageDLL.h"
#include "EmployeeOperations.h"
#include "EmployeeFilterProxyModel.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_addButton_clicked();
    void on_removeButton_clicked();
    void on_exportButton_clicked();
    void on_importButton_clicked();
    void on_filterTextChanged(const QString &text);

private:
    Ui::MainWindow *ui;
    QStandardItemModel *model;
    EmployeeFilterProxyModel *proxyModel;
    ManageDLL dll;
    EmployeeOperations *employeeOps;
};

#endif // MAINWINDOW_H
