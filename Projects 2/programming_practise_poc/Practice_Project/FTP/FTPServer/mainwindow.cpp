#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QFileDialog>
#include <QMessageBox>
#include <QTreeWidgetItem>
#include <QDebug>


MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow) {
    ui->setupUi(this);
    ftpServer = new FTPServer(this);

    connect(ftpServer, &FTPServer::clientConnected, this, &MainWindow::showClientConnected);
    connect(ftpServer, &FTPServer::fileReceived, this, &MainWindow::showFileReceived);
    connect(ftpServer, &FTPServer::serverError, this, &MainWindow::showError);
}

void MainWindow::on_btnStartServer_clicked() {
    quint16 port = ui->lineEditPort->text().toUShort();
    ftpServer->startServer(port);
    qDebug()<<"started the server at: " <<port;

}

void MainWindow::on_btnSetRootDir_clicked() {
    QString dir = QFileDialog::getExistingDirectory(this, "Select Directory");
    if (!dir.isEmpty()) {
        ui->lineEditRootDir->setText(dir);
        ftpServer->setRootDirectory(dir);
    }
}

void MainWindow::showClientConnected(QString client) {
    ui->textLog->append("Client connected: " + client);
}

void MainWindow::showFileReceived(QString file) {
    ui->textLog->append("File received: " + file);

    //Update treeWidgetFiles
    QTreeWidgetItem *item = new QTreeWidgetItem(ui->treeWidgetFiles);
    item->setText(0, QFileInfo(file).fileName());
    item->setText(1, file);
    ui->treeWidgetFiles->addTopLevelItem(item);
}

void MainWindow::showError(QString error) {
    QMessageBox::critical(this, "Server Error", error);
}

MainWindow::~MainWindow(){
    delete ui;
}
