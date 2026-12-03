#include "settingsdialog.h"
#include "appsettings.h"

#include <QLineEdit>
#include <QSpinBox>
#include <QCheckBox>
#include <QComboBox>
#include <QLabel>
#include <QPushButton>
#include <QFormLayout>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QDialogButtonBox>
#include <QMessageBox>
#include <QSettings>
#include <QFileInfo>

namespace AiChat {

SettingsDialog::SettingsDialog(AppSettings *settings, QWidget *parent)
    : QDialog(parent)
    , m_settings(settings)
    , apiKeyEdit(nullptr)
    , toggleKeyButton(nullptr)
    , appIdEdit(nullptr)
    , apiUrlEdit(nullptr)
    , intervalSpin(nullptr)
    , darkModeCheck(nullptr)
    , configLocationCombo(nullptr)
    , pathLabel(nullptr)
    , resetButton(nullptr)
    , okButton(nullptr)
    , cancelButton(nullptr)
{
    setWindowTitle(tr("AI Chat — Settings"));
    setMinimumWidth(540);

    // ---------- API Key ----------
    apiKeyEdit = new QLineEdit(this);
    apiKeyEdit->setEchoMode(QLineEdit::Password);
    apiKeyEdit->setPlaceholderText(tr("Bearer token"));

    toggleKeyButton = new QPushButton(QString::fromUtf8("👁"), this);
    toggleKeyButton->setFixedWidth(34);
    toggleKeyButton->setCheckable(true);

    QHBoxLayout *keyRow = new QHBoxLayout;
    keyRow->addWidget(apiKeyEdit, 1);
    keyRow->addWidget(toggleKeyButton, 0);

    // ---------- App ID ----------
    appIdEdit = new QLineEdit(this);
    appIdEdit->setPlaceholderText(tr("FastGPT app ID"));

    // ---------- API URL ----------
    apiUrlEdit = new QLineEdit(this);
    apiUrlEdit->setPlaceholderText(tr("https://..."));

    // ---------- Interval ----------
    intervalSpin = new QSpinBox(this);
    intervalSpin->setRange(5, 3600);
    intervalSpin->setSuffix(tr(" s"));

    // ---------- Config location ----------
    configLocationCombo = new QComboBox(this);
    configLocationCombo->addItem(tr("Next to executable (portable)"),
                                 int(AppSettings::NextToExe));
    configLocationCombo->addItem(tr("User AppData (%APPDATA%\\Uperlogic)"),
                                 int(AppSettings::AppDataUperlogic));

    // ---------- Dark mode ----------
    darkModeCheck = new QCheckBox(tr("Dark theme"), this);

    // ---------- Form ----------
    QFormLayout *form = new QFormLayout;
    form->addRow(tr("API Key:"),       keyRow);
    form->addRow(tr("App ID:"),        appIdEdit);
    form->addRow(tr("API URL:"),       apiUrlEdit);
    form->addRow(tr("Status poll:"),   intervalSpin);
    form->addRow(tr("Config location:"), configLocationCombo);
    form->addRow(QString(),            darkModeCheck);

    // ---------- Config path info ----------
    pathLabel = new QLabel(this);
    pathLabel->setWordWrap(true);
    pathLabel->setStyleSheet("color: #888; font-size: 11px;");
    pathLabel->setText(tr("Config file: %1").arg(m_settings->configFilePath()));

    // ---------- Buttons ----------
    resetButton = new QPushButton(tr("Reset to Defaults"), this);

    QDialogButtonBox *buttonBox = new QDialogButtonBox(this);
    okButton     = buttonBox->addButton(QDialogButtonBox::Ok);
    cancelButton = buttonBox->addButton(QDialogButtonBox::Cancel);
    okButton->setText(tr("Save"));
    cancelButton->setText(tr("Cancel"));

    QHBoxLayout *bottomRow = new QHBoxLayout;
    bottomRow->addWidget(resetButton);
    bottomRow->addStretch();
    bottomRow->addWidget(buttonBox);

    // ---------- Main layout ----------
    QVBoxLayout *main = new QVBoxLayout(this);
    main->addLayout(form);
    main->addWidget(pathLabel);
    main->addSpacing(8);
    main->addLayout(bottomRow);

    // ---------- Signals ----------
    connect(okButton,        &QPushButton::clicked, this, &SettingsDialog::onAccepted);
    connect(cancelButton,    &QPushButton::clicked, this, &QDialog::reject);
    connect(resetButton,     &QPushButton::clicked, this, &SettingsDialog::onResetDefaults);
    connect(toggleKeyButton, &QPushButton::clicked, this, &SettingsDialog::onToggleKeyVisibility);

    // Update the config path hint live
    connect(configLocationCombo,
            static_cast<void(QComboBox::*)(int)>(&QComboBox::currentIndexChanged),
            this, [this](int) {
        AppSettings::ConfigLocation loc =
            AppSettings::ConfigLocation(configLocationCombo->currentData().toInt());
        pathLabel->setText(tr("Config file: %1")
                           .arg(AppSettings::configFilePath(loc)));
    });

    loadFromSettings();
}

SettingsDialog::~SettingsDialog()
{
}

void SettingsDialog::loadFromSettings()
{
    apiKeyEdit->setText(m_settings->apiKey());
    appIdEdit->setText(m_settings->appId());
    apiUrlEdit->setText(m_settings->apiUrl());
    intervalSpin->setValue(m_settings->statusIntervalMs() / 1000);
    darkModeCheck->setChecked(m_settings->darkMode());

    int idx = configLocationCombo->findData(int(m_settings->configLocation()));
    if (idx >= 0) configLocationCombo->setCurrentIndex(idx);

    pathLabel->setText(tr("Config file: %1").arg(m_settings->configFilePath()));
}

void SettingsDialog::onAccepted()
{
    if (!validate()) return;

    // Detect location change before we start saving
    AppSettings::ConfigLocation newLoc =
        AppSettings::ConfigLocation(configLocationCombo->currentData().toInt());
    bool locationChanging = (newLoc != m_settings->configLocation());

    // Apply values
    m_settings->setApiKey(apiKeyEdit->text().trimmed());
    m_settings->setAppId(appIdEdit->text().trimmed());
    m_settings->setApiUrl(apiUrlEdit->text().trimmed());
    m_settings->setStatusIntervalMs(intervalSpin->value() * 1000);
    m_settings->setDarkMode(darkModeCheck->isChecked());

    if (locationChanging)
        m_settings->setConfigLocation(newLoc);

    accept();
}

void SettingsDialog::onResetDefaults()
{
    QMessageBox::StandardButton r = QMessageBox::question(
        this,
        tr("Reset Settings"),
        tr("Reset all settings to their default values?"),
        QMessageBox::Yes | QMessageBox::No);

    if (r != QMessageBox::Yes) return;

    m_settings->resetToDefaults();
    loadFromSettings();
}

void SettingsDialog::onToggleKeyVisibility()
{
    apiKeyEdit->setEchoMode(toggleKeyButton->isChecked()
                            ? QLineEdit::Normal
                            : QLineEdit::Password);
}

bool SettingsDialog::validate()
{
    if (apiKeyEdit->text().trimmed().isEmpty()) {
        QMessageBox::warning(this, tr("Invalid"), tr("API Key cannot be empty."));
        apiKeyEdit->setFocus();
        return false;
    }
    if (appIdEdit->text().trimmed().isEmpty()) {
        QMessageBox::warning(this, tr("Invalid"), tr("App ID cannot be empty."));
        appIdEdit->setFocus();
        return false;
    }

    QString url = apiUrlEdit->text().trimmed();
    if (url.isEmpty()) {
        QMessageBox::warning(this, tr("Invalid"), tr("API URL cannot be empty."));
        apiUrlEdit->setFocus();
        return false;
    }
    if (!url.startsWith("http://") && !url.startsWith("https://")) {
        QMessageBox::warning(this, tr("Invalid"),
                             tr("API URL must start with http:// or https://"));
        apiUrlEdit->setFocus();
        return false;
    }
    return true;
}

} // namespace AiChat
