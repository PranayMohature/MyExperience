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
#include <QtGui/QAction>
#include <QtWidgets/QApplication>
#include <QtWidgets/QDockWidget>
#include <QtWidgets/QGraphicsView>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenu>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QToolBar>
#include <QtWidgets/QTreeView>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QAction *actionLoad_PDF;
    QAction *actionExit;
    QAction *actionZoom_In;
    QAction *actionZoom_Out;
    QAction *actionFit_to_Width;
    QAction *actionAbout;
    QAction *actionPrevious;
    QAction *actionNext;
    QAction *actiondropdown;
    QAction *actionCopy;
    QAction *actionSearch;
    QWidget *centralWidget;
    QGridLayout *gridLayout;
    QGraphicsView *graphicsView;
    QMenuBar *menuBar;
    QMenu *menuFile;
    QMenu *menuView;
    QToolBar *toolBar;
    QStatusBar *statusBar;
    QDockWidget *tocDock;
    QWidget *dockWidgetContents_3;
    QGridLayout *gridLayout_2;
    QTreeView *tocTreeView;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(1131, 648);
        MainWindow->setAnimated(true);
        actionLoad_PDF = new QAction(MainWindow);
        actionLoad_PDF->setObjectName("actionLoad_PDF");
        QIcon icon;
        icon.addFile(QString::fromUtf8(":/rec/img/file.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        actionLoad_PDF->setIcon(icon);
        actionExit = new QAction(MainWindow);
        actionExit->setObjectName("actionExit");
        QIcon icon1;
        icon1.addFile(QString::fromUtf8(":/rec/img/exit.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        actionExit->setIcon(icon1);
        actionZoom_In = new QAction(MainWindow);
        actionZoom_In->setObjectName("actionZoom_In");
        QIcon icon2;
        icon2.addFile(QString::fromUtf8(":/rec/img/zoomin.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        actionZoom_In->setIcon(icon2);
        actionZoom_Out = new QAction(MainWindow);
        actionZoom_Out->setObjectName("actionZoom_Out");
        QIcon icon3;
        icon3.addFile(QString::fromUtf8(":/rec/img/zoomout.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        actionZoom_Out->setIcon(icon3);
        actionFit_to_Width = new QAction(MainWindow);
        actionFit_to_Width->setObjectName("actionFit_to_Width");
        QIcon icon4;
        icon4.addFile(QString::fromUtf8(":/rec/img/fit.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        actionFit_to_Width->setIcon(icon4);
        actionAbout = new QAction(MainWindow);
        actionAbout->setObjectName("actionAbout");
        QIcon icon5;
        icon5.addFile(QString::fromUtf8(":/rec/img/about.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        actionAbout->setIcon(icon5);
        actionPrevious = new QAction(MainWindow);
        actionPrevious->setObjectName("actionPrevious");
        QIcon icon6;
        icon6.addFile(QString::fromUtf8(":/rec/img/previous.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        actionPrevious->setIcon(icon6);
        actionNext = new QAction(MainWindow);
        actionNext->setObjectName("actionNext");
        QIcon icon7;
        icon7.addFile(QString::fromUtf8(":/rec/img/next.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        actionNext->setIcon(icon7);
        actiondropdown = new QAction(MainWindow);
        actiondropdown->setObjectName("actiondropdown");
        actiondropdown->setEnabled(true);
        QIcon icon8;
        icon8.addFile(QString::fromUtf8(":/rec/img/dropdown.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        actiondropdown->setIcon(icon8);
        QFont font;
        font.setPointSize(8);
        font.setItalic(true);
        actiondropdown->setFont(font);
        actiondropdown->setMenuRole(QAction::MenuRole::TextHeuristicRole);
        actionCopy = new QAction(MainWindow);
        actionCopy->setObjectName("actionCopy");
        QIcon icon9;
        icon9.addFile(QString::fromUtf8(":/rec/img/copy.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        actionCopy->setIcon(icon9);
        actionCopy->setMenuRole(QAction::MenuRole::TextHeuristicRole);
        actionSearch = new QAction(MainWindow);
        actionSearch->setObjectName("actionSearch");
        QIcon icon10;
        icon10.addFile(QString::fromUtf8(":/rec/img/search.png"), QSize(), QIcon::Mode::Normal, QIcon::State::Off);
        actionSearch->setIcon(icon10);
        centralWidget = new QWidget(MainWindow);
        centralWidget->setObjectName("centralWidget");
        gridLayout = new QGridLayout(centralWidget);
        gridLayout->setSpacing(6);
        gridLayout->setContentsMargins(11, 11, 11, 11);
        gridLayout->setObjectName("gridLayout");
        graphicsView = new QGraphicsView(centralWidget);
        graphicsView->setObjectName("graphicsView");

        gridLayout->addWidget(graphicsView, 0, 0, 1, 1);

        MainWindow->setCentralWidget(centralWidget);
        menuBar = new QMenuBar(MainWindow);
        menuBar->setObjectName("menuBar");
        menuBar->setGeometry(QRect(0, 0, 1131, 22));
        menuFile = new QMenu(menuBar);
        menuFile->setObjectName("menuFile");
        menuView = new QMenu(menuBar);
        menuView->setObjectName("menuView");
        MainWindow->setMenuBar(menuBar);
        toolBar = new QToolBar(MainWindow);
        toolBar->setObjectName("toolBar");
        MainWindow->addToolBar(Qt::ToolBarArea::TopToolBarArea, toolBar);
        statusBar = new QStatusBar(MainWindow);
        statusBar->setObjectName("statusBar");
        MainWindow->setStatusBar(statusBar);
        tocDock = new QDockWidget(MainWindow);
        tocDock->setObjectName("tocDock");
        dockWidgetContents_3 = new QWidget();
        dockWidgetContents_3->setObjectName("dockWidgetContents_3");
        gridLayout_2 = new QGridLayout(dockWidgetContents_3);
        gridLayout_2->setSpacing(6);
        gridLayout_2->setContentsMargins(11, 11, 11, 11);
        gridLayout_2->setObjectName("gridLayout_2");
        tocTreeView = new QTreeView(dockWidgetContents_3);
        tocTreeView->setObjectName("tocTreeView");

        gridLayout_2->addWidget(tocTreeView, 0, 0, 1, 1);

        tocDock->setWidget(dockWidgetContents_3);
        MainWindow->addDockWidget(Qt::DockWidgetArea::LeftDockWidgetArea, tocDock);

        menuBar->addAction(menuFile->menuAction());
        menuBar->addAction(menuView->menuAction());
        menuFile->addAction(actionLoad_PDF);
        menuFile->addAction(actionExit);
        menuView->addAction(actionZoom_In);
        menuView->addAction(actionZoom_Out);
        menuView->addAction(actionFit_to_Width);
        toolBar->addAction(actionLoad_PDF);
        toolBar->addAction(actionSearch);
        toolBar->addAction(actionPrevious);
        toolBar->addAction(actionNext);
        toolBar->addAction(actionFit_to_Width);
        toolBar->addAction(actionZoom_Out);
        toolBar->addAction(actionZoom_In);
        toolBar->addAction(actiondropdown);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "Manual Viewer_V1.0.1", nullptr));
        actionLoad_PDF->setText(QCoreApplication::translate("MainWindow", "Load PDF", nullptr));
        actionExit->setText(QCoreApplication::translate("MainWindow", "Exit", nullptr));
        actionZoom_In->setText(QCoreApplication::translate("MainWindow", "Zoom In", nullptr));
        actionZoom_Out->setText(QCoreApplication::translate("MainWindow", "Zoom Out", nullptr));
        actionFit_to_Width->setText(QCoreApplication::translate("MainWindow", "Fit to Width", nullptr));
        actionAbout->setText(QCoreApplication::translate("MainWindow", "About", nullptr));
        actionPrevious->setText(QCoreApplication::translate("MainWindow", "Previous", nullptr));
#if QT_CONFIG(tooltip)
        actionPrevious->setToolTip(QCoreApplication::translate("MainWindow", "Previous", nullptr));
#endif // QT_CONFIG(tooltip)
        actionNext->setText(QCoreApplication::translate("MainWindow", "Next", nullptr));
#if QT_CONFIG(tooltip)
        actionNext->setToolTip(QCoreApplication::translate("MainWindow", "Next", nullptr));
#endif // QT_CONFIG(tooltip)
        actiondropdown->setText(QCoreApplication::translate("MainWindow", "dropdown", nullptr));
#if QT_CONFIG(tooltip)
        actiondropdown->setToolTip(QCoreApplication::translate("MainWindow", "Manuals", nullptr));
#endif // QT_CONFIG(tooltip)
        actionCopy->setText(QCoreApplication::translate("MainWindow", "Copy", nullptr));
#if QT_CONFIG(tooltip)
        actionCopy->setToolTip(QCoreApplication::translate("MainWindow", "copyText", nullptr));
#endif // QT_CONFIG(tooltip)
        actionSearch->setText(QCoreApplication::translate("MainWindow", "search", nullptr));
#if QT_CONFIG(tooltip)
        actionSearch->setToolTip(QCoreApplication::translate("MainWindow", "search", nullptr));
#endif // QT_CONFIG(tooltip)
        menuFile->setTitle(QCoreApplication::translate("MainWindow", "File", nullptr));
        menuView->setTitle(QCoreApplication::translate("MainWindow", "View", nullptr));
        toolBar->setWindowTitle(QCoreApplication::translate("MainWindow", "toolBar", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
