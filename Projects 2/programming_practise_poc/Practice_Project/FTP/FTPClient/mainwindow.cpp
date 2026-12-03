#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QFileDialog>
#include <QMessageBox>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow) {
    ui->setupUi(this);
    ftpClient = new FTPClient(this);

    connect(ftpClient, &FTPClient::progressUpdated, this, &MainWindow::updateProgress);
    connect(ftpClient, &FTPClient::connectionError, this, &MainWindow::showError);
    connect(ftpClient, &FTPClient::fileTransferComplete, this, &MainWindow::showSuccess);
    connect(ftpClient, &FTPClient::connectionSuccess, this, [](){
        QMessageBox::information(nullptr, "Connected", "Successfully connected to server.");
    });
}

void MainWindow::on_btnConnect_clicked() {
    QString ip = ui->lineEditIp->text();
    quint16 port = ui->lineEditPort->text().toUShort();
    ftpClient->connectToServer(ip, port);
}

void MainWindow::on_btnSelectFiles_clicked() {
    QStringList files = QFileDialog::getOpenFileNames(this, "Select Files to Send");

    if (files.isEmpty()) return;

    ftpClient->selectFiles(files);

    ui->listWidgetFiles->clear();
    for (const QString &file : files) {
        ui->listWidgetFiles->addItem(QFileInfo(file).fileName());
    }
}

void MainWindow::on_btnSendFiles_clicked() {
    ftpClient->sendFiles();
}

void MainWindow::updateProgress(int progress) {
    ui->progressBar->setValue(progress);
}

void MainWindow::showError(QString error) {
    QMessageBox::warning(this, "Error", error);
}

void MainWindow::showSuccess() {
    if (ui->progressBar->value() == 100) {
        QMessageBox::information(this, "Success", "Files sent successfully!");
    }
}

MainWindow::~MainWindow() {
    delete ui;
}
