#include "MainWindow.h"
#include "ui_MainWindow.h"
#include <QMessageBox>
#include <QDebug>



MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow), model(new QStandardItemModel(this)),
      proxyModel(new EmployeeFilterProxyModel(this)), employeeOps(nullptr) {

    ui->setupUi(this);

    // Load DLL
    if (!dll.loadLibrary()) {
        QMessageBox::critical(this, "Error", "Failed to load EmployeeData.dll.");
        qApp->quit();
        return;
    }

    employeeOps = new EmployeeOperations(dll, model);

    // Set up table view
    proxyModel->setSourceModel(model);
    proxyModel->setFilterCaseSensitivity(Qt::CaseInsensitive);
    proxyModel->setFilterKeyColumn(1);
    ui->tableView->setModel(proxyModel);
    ui->tableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableView->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->tableView->horizontalHeader()->setStretchLastSection(true);
    connect(ui->lineEditFilter, &QLineEdit::textChanged, this, &MainWindow::on_filterTextChanged);

    // Load employees table
    employeeOps->updateTable();
}

//call addemployee - EmployeeOperations
void MainWindow::on_addButton_clicked() {
    int id = ui->idInput->text().toInt();
    QString name = ui->nameInput->text();
    QString email = ui->emailInput->text();

    if (id <= 0 || name.isEmpty() || email.isEmpty()) {
        QMessageBox::warning(this, "Error", "All fields are required.");
        return;
    }

    employeeOps->addEmployee(id, name, email);
    ui->idInput->clear();
    ui->nameInput->clear();
    ui->emailInput->clear();
}

//call removeemployee - EmployeeOperations
void MainWindow::on_removeButton_clicked() {
    QModelIndex index = ui->tableView->currentIndex();
    if (!index.isValid()) {
        QMessageBox::warning(this, "Error", "Select an employee to remove.");
        return;
    }

    int id = model->item(index.row(), 0)->text().toInt();
    employeeOps->removeEmployee(id);
}
//call exportemployee - EmployeeOperations
void MainWindow::on_exportButton_clicked() {
    employeeOps->exportToJson();
}
//call importemployee - EmployeeOperations
void MainWindow::on_importButton_clicked() {
    employeeOps->importFromJson();
}
//call filteremployee - EmployeeOperations
void MainWindow::on_filterTextChanged(const QString &text) {
    if (!proxyModel) return;
    proxyModel->setFilterString(text);
}


MainWindow::~MainWindow() {
    delete ui;
    delete employeeOps;
}
