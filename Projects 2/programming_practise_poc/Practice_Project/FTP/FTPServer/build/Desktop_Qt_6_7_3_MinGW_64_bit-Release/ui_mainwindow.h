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
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QTreeWidget>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralWidget;
    QVBoxLayout *verticalLayout;
    QLabel *label;
    QGridLayout *gridLayout_2;
    QLabel *port_Text;
    QLineEdit *lineEditPort;
    QPushButton *btnStartServer;
    QGridLayout *gridLayout;
    QLabel *root_Dir;
    QLineEdit *lineEditRootDir;
    QPushButton *btnSetRootDir;
    QTextEdit *textLog;
    QTreeWidget *treeWidgetFiles;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(717, 449);
        centralWidget = new QWidget(MainWindow);
        centralWidget->setObjectName("centralWidget");
        verticalLayout = new QVBoxLayout(centralWidget);
        verticalLayout->setSpacing(6);
        verticalLayout->setContentsMargins(11, 11, 11, 11);
        verticalLayout->setObjectName("verticalLayout");
        label = new QLabel(centralWidget);
        label->setObjectName("label");
        QFont font;
        font.setFamilies({QString::fromUtf8("Georgia")});
        font.setPointSize(13);
        font.setBold(true);
        label->setFont(font);
        label->setAlignment(Qt::AlignCenter);
        label->setWordWrap(true);
        label->setMargin(0);
        label->setIndent(-1);

        verticalLayout->addWidget(label);

        gridLayout_2 = new QGridLayout();
        gridLayout_2->setSpacing(6);
        gridLayout_2->setObjectName("gridLayout_2");
        port_Text = new QLabel(centralWidget);
        port_Text->setObjectName("port_Text");
        QFont font1;
        font1.setFamilies({QString::fromUtf8("Georgia")});
        font1.setPointSize(13);
        port_Text->setFont(font1);

        gridLayout_2->addWidget(port_Text, 0, 0, 1, 1);

        lineEditPort = new QLineEdit(centralWidget);
        lineEditPort->setObjectName("lineEditPort");

        gridLayout_2->addWidget(lineEditPort, 0, 1, 1, 1);

        btnStartServer = new QPushButton(centralWidget);
        btnStartServer->setObjectName("btnStartServer");
        QFont font2;
        font2.setFamilies({QString::fromUtf8("Georgia")});
        font2.setPointSize(10);
        btnStartServer->setFont(font2);

        gridLayout_2->addWidget(btnStartServer, 0, 2, 1, 1);


        verticalLayout->addLayout(gridLayout_2);

        gridLayout = new QGridLayout();
        gridLayout->setSpacing(6);
        gridLayout->setObjectName("gridLayout");
        root_Dir = new QLabel(centralWidget);
        root_Dir->setObjectName("root_Dir");
        root_Dir->setFont(font1);

        gridLayout->addWidget(root_Dir, 0, 0, 1, 1);

        lineEditRootDir = new QLineEdit(centralWidget);
        lineEditRootDir->setObjectName("lineEditRootDir");

        gridLayout->addWidget(lineEditRootDir, 1, 0, 1, 1);

        btnSetRootDir = new QPushButton(centralWidget);
        btnSetRootDir->setObjectName("btnSetRootDir");
        QFont font3;
        font3.setFamilies({QString::fromUtf8("Georgia")});
        font3.setPointSize(11);
        btnSetRootDir->setFont(font3);

        gridLayout->addWidget(btnSetRootDir, 1, 1, 1, 1);


        verticalLayout->addLayout(gridLayout);

        textLog = new QTextEdit(centralWidget);
        textLog->setObjectName("textLog");
        QSizePolicy sizePolicy(QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Maximum);
        sizePolicy.setHorizontalStretch(5);
        sizePolicy.setVerticalStretch(21);
        sizePolicy.setHeightForWidth(textLog->sizePolicy().hasHeightForWidth());
        textLog->setSizePolicy(sizePolicy);
        textLog->setSizeIncrement(QSize(0, 0));
        textLog->setFont(font3);

        verticalLayout->addWidget(textLog);

        treeWidgetFiles = new QTreeWidget(centralWidget);
        QTreeWidgetItem *__qtreewidgetitem = new QTreeWidgetItem();
        __qtreewidgetitem->setText(0, QString::fromUtf8("1"));
        treeWidgetFiles->setHeaderItem(__qtreewidgetitem);
        treeWidgetFiles->setObjectName("treeWidgetFiles");

        verticalLayout->addWidget(treeWidgetFiles);

        MainWindow->setCentralWidget(centralWidget);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "MainWindow", nullptr));
        label->setText(QCoreApplication::translate("MainWindow", "FTP SERVER", nullptr));
        port_Text->setText(QCoreApplication::translate("MainWindow", "Port", nullptr));
        btnStartServer->setText(QCoreApplication::translate("MainWindow", "Start Server", nullptr));
        root_Dir->setText(QCoreApplication::translate("MainWindow", "Root Directory", nullptr));
        btnSetRootDir->setText(QCoreApplication::translate("MainWindow", "Set Root", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
