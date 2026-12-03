#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include "versionqueryapi.h"
#include "versionpopupdialog.h"
#include "translationhelper.h"
#include <QDebug>
#include <QMessageBox>
#include <QMenu>
#include <QAction>
#include <QActionGroup>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , versionChecker_(new UTIL::VersionChecker(this))
{
    ui->setupUi(this);
    ui->textResult->setOpenExternalLinks(true);

    setupLanguageMenu();
    setupConnections();
    ui->spinMajor->setValue(1);
    ui->spinMinor->setValue(0);
    ui->spinPatch->setValue(0);
    ui->lineProduct->setPlaceholderText("Enter product name (e.g., Uperlogic)");

    retranslateUi();
}

void MainWindow::setupLanguageMenu()
{
    auto& transHelper = UTIL::TranslationHelper::instance();

    QMenu* languageMenu = new QMenu(tr("Language"), this);
    langActionGroup_ = new QActionGroup(this);
    langActionGroup_->setExclusive(true);

    const QStringList locales = transHelper.availableLanguages();
    for (const QString& locale : locales) {
        QAction* action = new QAction(transHelper.languageDisplayName(locale), this);
        action->setCheckable(true);
        action->setData(locale);

        if (locale == transHelper.currentLocale())
            action->setChecked(true);

        connect(action, &QAction::triggered, [this, locale]() {
            changeLanguage(locale);
        });

        languageMenu->addAction(action);
        langActionGroup_->addAction(action);
    }

    ui->menubar->addMenu(languageMenu);
}

void MainWindow::setupConnections()
{
    connect(versionChecker_, &UTIL::VersionChecker::versionCheckCompleted,
            this, &MainWindow::onVersionCheckCompleted);

    connect(&UTIL::TranslationHelper::instance(),
            &UTIL::TranslationHelper::languageChanged,
            this, &MainWindow::retranslateUi);
}

void MainWindow::changeLanguage(const QString& locale)
{
    UTIL::TranslationHelper::instance().switchLanguage(locale);
    if (langActionGroup_) {
        const QList<QAction*> actions = langActionGroup_->actions();
        for (QAction* a : actions) {
            if (a->data().toString() == locale) {
                a->setChecked(true);
                break;
            }
        }
    }
}

//================================================================================================
void MainWindow::retranslateUi()
{
    setWindowTitle(tr("VersionChecker"));
    ui->labelTitle->setText(tr("Software Version Check"));
    ui->btnRefresh->setText(tr("Refresh"));
    ui->btnExit->setText(tr("Exit"));
    ui->tabWidget->setTabText(0, tr("Query Version"));
    ui->groupQuery->setTitle(tr("Check for Updates"));
    ui->labelProduct->setText(tr("Product ID:"));
    ui->labelVersion->setText(tr("Current Version:"));
    ui->Major->setText(tr("Major"));
    ui->Minor->setText(tr("Minor"));
    ui->Patch->setText(tr("Patch"));
    ui->lineProduct->setPlaceholderText(tr("Enter product name (e.g., Uperlogic)"));
    ui->btnCheck->setText(tr("CHECK"));

    const QList<QAction*> menuBarActions = ui->menubar->actions();
    for (QAction* a : menuBarActions) {
        if (a->menu() && langActionGroup_ &&
            !langActionGroup_->actions().isEmpty() &&
            a->menu()->actions().contains(langActionGroup_->actions().first()))
        {
            a->setText(tr("Language"));
            break;
        }
    }

    const QString current = ui->textResult->toPlainText().trimmed();
    if (current.isEmpty() || isReadyStatus(current)) {
        ui->textResult->clear();
        ui->textResult->append(tr("Status: Ready"));
    }
}

bool MainWindow::isReadyStatus(const QString& text) const
{
    static const QStringList readyStrings = {
        "Status: Ready",
        "\u72b6\u6001\uff1a\u5c31\u7eea",
        "\u72c0\u614b\uff1a\u5c31\u7dd2",
        "Statut : Pr\u00eat"
    };
    for (const QString& s : readyStrings) {
        if (text.contains(s))
            return true;
    }
    return false;
}

//================================================================================================
void MainWindow::on_btnRefresh_clicked()
{
    qDebug() << "Refreshing interface...";
    ui->textResult->clear();
    ui->textResult->append(tr("Status: Ready"));
    ui->lineProduct->clear();
    ui->spinMajor->setValue(1);
    ui->spinMinor->setValue(0);
    ui->spinPatch->setValue(0);
}

void MainWindow::on_btnCheck_clicked()
{
    QString product = ui->lineProduct->text().trimmed();
    int major = ui->spinMajor->value();
    int minor = ui->spinMinor->value();
    int patch = ui->spinPatch->value();

    if (product.isEmpty()) {
        QMessageBox::warning(this, tr("Input Error"), tr("Please enter a product name."));
        return;
    }

    QString currentVersionStr = QString("%1.%2.%3").arg(major).arg(minor).arg(patch);
    qDebug() << "Checking version for product:" << product
                 << "Version:" << major << "." << minor << "." << patch;

    ui->textResult->clear();
    ui->textResult->append(tr("Checking for updates..."));
    ui->textResult->append(tr("Sending encrypted request..."));
    ui->btnCheck->setEnabled(false);

    pendingDialog_ = new UTIL::VersionPopupDialog(currentVersionStr,
                                                  "",
                                                  this);
    bool isNumeric;
    product.toInt(&isNumeric);
    pendingDialog_->setEmoji(isNumeric ? "🚀" : "🔍");
    pendingDialog_->setCheckingState();
    pendingDialog_->show();
    versionChecker_->NewVersionCheckAsync(product, major, minor, patch);
}

void MainWindow::updateResultDisplay(const UTIL::QueryResult& result)
{
    ui->textResult->clear();

    switch (result.res_) {
    case UTIL::QueryResult::RES_ERROR:
        ui->textResult->append("<b>" + tr("Status: Error") + "</b>");
        ui->textResult->append(tr("Error:") + " " + result.error_message_);
        ui->textResult->append(tr("Please check the Product ID and try again."));
        break;

    case UTIL::QueryResult::RES_NO_NEW_VERSION:
        ui->textResult->append("<b>" + tr("Status: Up to Date") + "</b>");
        ui->textResult->append(tr("Your software is already the latest version."));
        break;

    case UTIL::QueryResult::RES_NEW_VERSION_FOUND:
        ui->textResult->append("<b>" + tr("Status: New Version Available!") + "</b>");
        ui->textResult->append(tr("New Version:") + " " +
                    QString::number(result.major_) + "." +
                    QString::number(result.minor_) + "." +
                    QString::number(result.patch_));
        ui->textResult->append(tr("Download Link:") + " <a href=\"" + result.download_link_ + "\">"
                    + result.download_link_ + "</a>");
        break;

    default:
        ui->textResult->append("<b>" + tr("Status: Unknown Response") + "</b>");
        break;
    }
}

void MainWindow::onVersionCheckCompleted(const UTIL::QueryResult& result)
{
    ui->btnCheck->setEnabled(true);
    updateResultDisplay(result);

    if (pendingDialog_) {
        pendingDialog_->setResultState(result);
        pendingDialog_ = nullptr;
    }
}

void MainWindow::on_btnExit_clicked()
{
    QApplication::exit();
}

MainWindow::~MainWindow()
{
    delete ui;
}
