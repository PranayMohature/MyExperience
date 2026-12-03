#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QActionGroup>
#include "versionchecker.h"
#include "versionqueryapi.h"
#include "versionpopupdialog.h"
#include "translationhelper.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_btnRefresh_clicked();
    void on_btnCheck_clicked();
    void on_btnExit_clicked();
    void onVersionCheckCompleted(const UTIL::QueryResult& result);
    void changeLanguage(const QString& locale);
    void retranslateUi();

private:
    void setupConnections();
    void setupLanguageMenu();
    void updateResultDisplay(const UTIL::QueryResult& result);
    bool isReadyStatus(const QString& text) const;

    Ui::MainWindow*      ui;
    UTIL::VersionChecker* versionChecker_;
    QActionGroup*        langActionGroup_ { nullptr };
    UTIL::VersionPopupDialog* pendingDialog_ { nullptr };
};

#endif // MAINWINDOW_H
