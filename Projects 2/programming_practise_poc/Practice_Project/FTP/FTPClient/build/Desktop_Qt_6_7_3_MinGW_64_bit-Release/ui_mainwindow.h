/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.7.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QListWidget>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QProgressBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralWidget;
    QGridLayout *gridLayout;
    QPushButton *btnSelectFiles;
    QLineEdit *lineEditPort;
    QLabel *server_ip;
    QLabel *label;
    QProgressBar *progressBar;
    QLineEdit *lineEditIp;
    QListWidget *listWidgetFiles;
    QLabel *HEADING;
    QPushButton *btnConnect;
    QPushButton *btnSendFiles;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(717, 449);
        QFont font;
        font.setFamilies({QString::fromUtf8("Georgia")});
        font.setPointSize(11);
        MainWindow->setFont(font);
        centralWidget = new QWidget(MainWindow);
        centralWidget->setObjectName("centralWidget");
        gridLayout = new QGridLayout(centralWidget);
        gridLayout->setSpacing(6);
        gridLayout->setContentsMargins(11, 11, 11, 11);
        gridLayout->setObjectName("gridLayout");
        btnSelectFiles = new QPushButton(centralWidget);
        btnSelectFiles->setObjectName("btnSelectFiles");
        QFont font1;
        font1.setFamilies({QString::fromUtf8("Georgia")});
        font1.setPointSize(10);
        btnSelectFiles->setFont(font1);

        gridLayout->addWidget(btnSelectFiles, 5, 0, 1, 1);

        lineEditPort = new QLineEdit(centralWidget);
        lineEditPort->setObjectName("lineEditPort");
        QFont font2;
        font2.setFamilies({QString::fromUtf8("MS Shell Dlg 2")});
        lineEditPort->setFont(font2);

        gridLayout->addWidget(lineEditPort, 4, 0, 1, 2);

        server_ip = new QLabel(centralWidget);
        server_ip->setObjectName("server_ip");
        QFont font3;
        font3.setFamilies({QString::fromUtf8("Georgia")});
        font3.setPointSize(12);
        server_ip->setFont(font3);

        gridLayout->addWidget(server_ip, 1, 0, 1, 1);

        label = new QLabel(centralWidget);
        label->setObjectName("label");
        label->setFont(font3);

        gridLayout->addWidget(label, 3, 0, 1, 1);

        progressBar = new QProgressBar(centralWidget);
        progressBar->setObjectName("progressBar");
        progressBar->setValue(0);

        gridLayout->addWidget(progressBar, 8, 0, 1, 3);

        lineEditIp = new QLineEdit(centralWidget);
        lineEditIp->setObjectName("lineEditIp");
        lineEditIp->setFont(font2);

        gridLayout->addWidget(lineEditIp, 2, 0, 1, 2);

        listWidgetFiles = new QListWidget(centralWidget);
        listWidgetFiles->setObjectName("listWidgetFiles");

        gridLayout->addWidget(listWidgetFiles, 6, 0, 1, 3);

        HEADING = new QLabel(centralWidget);
        HEADING->setObjectName("HEADING");
        QFont font4;
        font4.setFamilies({QString::fromUtf8("Georgia")});
        font4.setPointSize(13);
        font4.setBold(true);
        HEADING->setFont(font4);
        HEADING->setAlignment(Qt::AlignCenter);

        gridLayout->addWidget(HEADING, 0, 0, 1, 3);

        btnConnect = new QPushButton(centralWidget);
        btnConnect->setObjectName("btnConnect");
        QSizePolicy sizePolicy(QSizePolicy::Policy::Fixed, QSizePolicy::Policy::Preferred);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(btnConnect->sizePolicy().hasHeightForWidth());
        btnConnect->setSizePolicy(sizePolicy);
        btnConnect->setFont(font1);

        gridLayout->addWidget(btnConnect, 2, 2, 3, 1);

        btnSendFiles = new QPushButton(centralWidget);
        btnSendFiles->setObjectName("btnSendFiles");

        gridLayout->addWidget(btnSendFiles, 7, 1, 1, 1);

        MainWindow->setCentralWidget(centralWidget);
        HEADING->raise();
        server_ip->raise();
        lineEditIp->raise();
        label->raise();
        lineEditPort->raise();
        btnConnect->raise();
        btnSelectFiles->raise();
        listWidgetFiles->raise();
        btnSendFiles->raise();
        progressBar->raise();

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "MainWindow", nullptr));
        btnSelectFiles->setText(QCoreApplication::translate("MainWindow", "Select Files", nullptr));
        lineEditPort->setPlaceholderText(QCoreApplication::translate("MainWindow", "Server Port ID", nullptr));
        server_ip->setText(QCoreApplication::translate("MainWindow", "Server IP", nullptr));
        label->setText(QCoreApplication::translate("MainWindow", "Port", nullptr));
        lineEditIp->setPlaceholderText(QCoreApplication::translate("MainWindow", "Enter ip:: 127.0.0.1", nullptr));
        HEADING->setText(QCoreApplication::translate("MainWindow", "FTP CLIENT", nullptr));
        btnConnect->setText(QCoreApplication::translate("MainWindow", "CONNECT", nullptr));
        btnSendFiles->setText(QCoreApplication::translate("MainWindow", "Send Files", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
