#ifndef VERSIONPOPUPDIALOG_H
#define VERSIONPOPUPDIALOG_H

#include <QDialog>
#include <QLabel>
#include <QPushButton>
#include <QProgressBar>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include "queryresult.h"

namespace UTIL {

class VersionPopupDialog : public QDialog
{
    Q_OBJECT

public:
    explicit VersionPopupDialog(const QString& currentVersion,
                                const QString& releaseNotesUrl = QString(),
                                QWidget *parent = nullptr);
    ~VersionPopupDialog();

    void setEmoji(const QString& emoji);
    void setCheckingState();
    void setResultState(const QueryResult& result);

private:
    QString currentVersion_;
    QString releaseNotesUrl_;
    QString emoji_;

    QVBoxLayout*  mainLayout          = nullptr;
    QLabel*       messageLabel        = nullptr;
    QLabel*       currentVersionLabel = nullptr;
    QLabel*       latestVersionLabel  = nullptr;
    QProgressBar* progressBar         = nullptr;
    QPushButton*  releaseNotesButton  = nullptr;
    QPushButton*  downloadButton      = nullptr;
    QPushButton*  closeButton         = nullptr;
};

} // namespace UTIL

#endif // VERSIONPOPUPDIALOG_H
