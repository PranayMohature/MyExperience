#include "versionpopupdialog.h"
#include <QDesktopServices>
#include <QUrl>

namespace UTIL {

VersionPopupDialog::VersionPopupDialog(const QString& currentVersion,
                                       const QString& releaseNotesUrl,
                                       QWidget *parent)
    : QDialog(parent)
    , currentVersion_(currentVersion)
    , releaseNotesUrl_(releaseNotesUrl)
    , emoji_("🔍")
{
    setWindowTitle(tr("Version Checker"));
    setModal(true);
    setFixedSize(400, 150);
    setWindowFlags(windowFlags() & ~Qt::WindowContextHelpButtonHint);

    mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(16, 12, 16, 12);
    mainLayout->setSpacing(8);

    // ── Status label row (top-right aligned, colored) ──────────────────────
    QHBoxLayout* statusRow = new QHBoxLayout();
    statusRow->addStretch();
    messageLabel = new QLabel(tr("Checking for updates..."), this);
    messageLabel->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
    messageLabel->setStyleSheet("color: #888; font-size: 12px;");
    statusRow->addWidget(messageLabel);

    // ── Current Version row ─────────────────────────────────────────────────
    QHBoxLayout* curRow = new QHBoxLayout();
    QLabel* curLabel = new QLabel(tr("Current Version:"), this);
    curLabel->setFixedWidth(110);
    curLabel->setStyleSheet("font-size: 12px;");
    currentVersionLabel = new QLabel(currentVersion_, this);
    currentVersionLabel->setStyleSheet(
        "border: 1px solid #ccc;"
        "background: #f5f5f5;"
        "padding: 3px 6px;"
        "font-size: 12px;"
        "border-radius: 3px;"
    );
    currentVersionLabel->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    curRow->addWidget(curLabel);
    curRow->addWidget(currentVersionLabel);

    // ── Latest Version row ──────────────────────────────────────────────────
    QHBoxLayout* latestRow = new QHBoxLayout();
    QLabel* latestLabel = new QLabel(tr("Latest Version:"), this);
    latestLabel->setFixedWidth(110);
    latestLabel->setStyleSheet("font-size: 12px;");
    latestVersionLabel = new QLabel(tr("—"), this);
    latestVersionLabel->setStyleSheet(
        "border: 1px solid #ccc;"
        "background: #f5f5f5;"
        "padding: 3px 6px;"
        "font-size: 12px;"
        "border-radius: 3px;"
    );
    latestVersionLabel->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    latestRow->addWidget(latestLabel);
    latestRow->addWidget(latestVersionLabel);

    // ── Progress bar (checking state only) ─────────────────────────────────
    progressBar = new QProgressBar(this);
    progressBar->setRange(0, 0);
    progressBar->setFixedHeight(4);
    progressBar->setTextVisible(false);
    progressBar->setVisible(false);

    // ── Button row — equal width buttons ───────────────────────────────────
    QHBoxLayout* buttonRow = new QHBoxLayout();
    buttonRow->setSpacing(8);

    QString btnStyle =
        "QPushButton {"
        "  font-size: 12px;"
        "  padding: 6px 0px;"
        "  border: 1px solid #bbb;"
        "  border-radius: 3px;"
        "  background: #e8e8e8;"
        "  color: #333;"
        "}"
        "QPushButton:hover { background: #d5d5d5; }"
        "QPushButton:pressed { background: #c0c0c0; }";

    releaseNotesButton = new QPushButton(tr("View Release Notes"), this);
    releaseNotesButton->setVisible(false);
    releaseNotesButton->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    releaseNotesButton->setFixedHeight(28);
    releaseNotesButton->setStyleSheet(btnStyle);

    downloadButton = new QPushButton(tr("Download Update"), this);
    downloadButton->setVisible(false);
    downloadButton->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    downloadButton->setFixedHeight(28);
    downloadButton->setStyleSheet(btnStyle);

    closeButton = new QPushButton(tr("Close"), this);
    closeButton->setVisible(false);
    closeButton->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    closeButton->setFixedHeight(28);
    closeButton->setStyleSheet(btnStyle);

    buttonRow->addWidget(releaseNotesButton);
    buttonRow->addWidget(downloadButton);
    buttonRow->addWidget(closeButton);

    // ── Assemble ────────────────────────────────────────────────────────────
    mainLayout->addLayout(statusRow);
    mainLayout->addLayout(curRow);
    mainLayout->addLayout(latestRow);
    mainLayout->addWidget(progressBar);
    mainLayout->addStretch();
    mainLayout->addLayout(buttonRow);

    // ── Connections ─────────────────────────────────────────────────────────
    connect(closeButton, &QPushButton::clicked, this, &QDialog::accept);

    connect(releaseNotesButton, &QPushButton::clicked, this, [this]() {
        if (!releaseNotesUrl_.isEmpty())
            QDesktopServices::openUrl(QUrl(releaseNotesUrl_));
    });
}

VersionPopupDialog::~VersionPopupDialog()
{
}

void VersionPopupDialog::setEmoji(const QString& emoji)
{
    emoji_ = emoji;
    // emoji no longer shown in this layout — kept for API compatibility
}

void VersionPopupDialog::setCheckingState()
{
    messageLabel->setText(tr("Checking for updates..."));
    messageLabel->setStyleSheet("color: #888; font-size: 12px;");
    latestVersionLabel->setText(tr("—"));
    progressBar->setVisible(true);
    releaseNotesButton->setVisible(false);
    downloadButton->setVisible(false);
    closeButton->setVisible(false);
    currentVersionLabel->setText(currentVersion_);
}

void VersionPopupDialog::setResultState(const QueryResult& result)
{
    progressBar->setVisible(false);
    currentVersionLabel->setText(currentVersion_);
    closeButton->setVisible(true);

    switch (result.res_) {
    case QueryResult::RES_ERROR:
        messageLabel->setText(tr("Error: %1").arg(result.error_message_));
        messageLabel->setStyleSheet("color: #c0392b; font-size: 12px;");
        latestVersionLabel->setText(tr("—"));
        releaseNotesButton->setVisible(false);
        downloadButton->setVisible(false);
        break;

    case QueryResult::RES_NO_NEW_VERSION:
        messageLabel->setText(tr("Already up to date"));
        messageLabel->setStyleSheet("color: #27ae60; font-size: 12px;");
        latestVersionLabel->setText(currentVersion_);
        releaseNotesButton->setVisible(false);
        downloadButton->setVisible(false);
        break;

    case QueryResult::RES_NEW_VERSION_FOUND:
        messageLabel->setText(tr("New Version Available!"));
        messageLabel->setStyleSheet("color: #c0392b; font-size: 12px; font-weight: bold;");
        latestVersionLabel->setText(
            QString("%1.%2.%3")
                .arg(result.major_)
                .arg(result.minor_)
                .arg(result.patch_)
        );
        // Release Notes only visible when URL is provided
        releaseNotesButton->setVisible(!releaseNotesUrl_.isEmpty());
        downloadButton->setVisible(true);

        disconnect(downloadButton, &QPushButton::clicked, nullptr, nullptr);
        connect(downloadButton, &QPushButton::clicked, this, [result]() {
            QDesktopServices::openUrl(QUrl(result.download_link_));
        });
        break;

    default:
        messageLabel->setText(tr("Unknown response. Please try again."));
        messageLabel->setStyleSheet("color: #888; font-size: 12px;");
        latestVersionLabel->setText(tr("—"));
        releaseNotesButton->setVisible(false);
        downloadButton->setVisible(false);
        break;
    }
}

} // namespace UTIL
