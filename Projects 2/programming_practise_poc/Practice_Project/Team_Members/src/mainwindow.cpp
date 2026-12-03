#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QJsonDocument>
#include <QFile>
#include <QMessageBox>


MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent), ui(new Ui::MainWindow),
    model(new QStandardItemModel(this)), manager(new EmployeeManager(model)) {

    ui->setupUi(this);
    ui->tableView->setModel(model);
    ui->tableView->horizontalHeader()->setStretchLastSection(true);

    model->setColumnCount(2);
    model->setHorizontalHeaderLabels({"Name", "Email"});

    connect(ui->btn_add, &QPushButton::clicked, this, &MainWindow::addUser);
    connect(ui->btn_remove, &QPushButton::clicked, this, &MainWindow::removeUser);
    connect(ui->lineEdit_filter, &QLineEdit::textChanged, this, &MainWindow::filterUsers);
    connect(ui->btn_import, &QPushButton::clicked, this, &MainWindow::importJson);
    connect(ui->btn_export, &QPushButton::clicked, this, &MainWindow::exportJson);
}

//calls add user - EMPLOYEE
void MainWindow::addUser() {
    if (!manager->addEmployee("New User", "user@fatek.com")) {
        QMessageBox::warning(this, "Error", "Invalid email format.");
    }
}

//calls remove user - EMPLOYEE
void MainWindow::removeUser() {
    QModelIndexList selected = ui->tableView->selectionModel()->selectedRows();
    for (const QModelIndex &index : selected) {
        manager->removeEmployee(index.row());
    }
}


//calls filter_case - EMPLOYEE
void MainWindow::filterUsers() {
    QString filterText = ui->lineEdit_filter->text().trimmed().toLower();
    for (int row = 0; row < model->rowCount(); ++row) {
        QString name = model->item(row, 0)->text().toLower();
        QString email = model->item(row, 1)->text().toLower();
        bool show = name.contains(filterText) || email.contains(filterText);
        ui->tableView->setRowHidden(row, !show);
    }
}

//calls export function - EMPLOYEE
void MainWindow::exportJson() {
    if (manager->removeDuplicates()) {
        QMessageBox::information(this, "Duplicates Removed", "Duplicate entries were removed.");
    }
    QJsonDocument doc(manager->toJson());

    QString filePath = QCoreApplication::applicationDirPath() + "/team.json";
    QFile file(filePath);

    if (file.open(QIODevice::WriteOnly)) {
        file.write(doc.toJson());
        file.close();
        QMessageBox::information(this, "Success", "Data exported successfully!");
    } else {
        QMessageBox::warning(this, "Error", "Failed to save JSON file.");
    }
}


//calls import function - EMPLOYEE
void MainWindow::importJson() {
    QString filePath = QCoreApplication::applicationDirPath() + "/team.json";
    QFile file(filePath);

    if (!file.exists()) {
        QMessageBox::warning(this, "Error", "JSON file not found in bin directory.");
        return;
    }
    if (!file.open(QIODevice::ReadOnly)) {
        QMessageBox::warning(this, "Error", "Failed to open JSON file.");
        return;
    }

    QByteArray data = file.readAll();
    file.close();

    if (data.isEmpty()) {
        QMessageBox::warning(this, "Import Failed", "The JSON file is empty.");
        return;
    }

    QJsonDocument doc = QJsonDocument::fromJson(data);

    if (!doc.isArray() || doc.array().isEmpty()) {
        QMessageBox::warning(this, "Import Failed", "The JSON file contains no valid data.");
        return;
    }
    if (manager->fromJson(doc.array())) {
        QMessageBox::information(this, "Success", "Data imported successfully!");
    }
}

MainWindow::~MainWindow() {
    delete ui;
    delete manager;
}
