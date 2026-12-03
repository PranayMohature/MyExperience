#ifndef SETTINGSDIALOG_H
#define SETTINGSDIALOG_H

#include <QDialog>
#include "aichatlib_global.h"

class QLineEdit;
class QSpinBox;
class QCheckBox;
class QLabel;
class QPushButton;
class QComboBox;

namespace AiChat {

class AppSettings;

class AICHATLIB_EXPORT SettingsDialog : public QDialog
{
    Q_OBJECT

public:
    explicit SettingsDialog(AppSettings *settings, QWidget *parent = nullptr);
    ~SettingsDialog();

private slots:
    void onAccepted();
    void onResetDefaults();
    void onToggleKeyVisibility();

private:
    void loadFromSettings();
    bool validate();

    AppSettings *m_settings;

    QLineEdit   *apiKeyEdit;
    QPushButton *toggleKeyButton;
    QLineEdit   *appIdEdit;
    QLineEdit   *apiUrlEdit;
    QSpinBox    *intervalSpin;
    QCheckBox   *darkModeCheck;
    QComboBox   *configLocationCombo;
    QLabel      *pathLabel;
    QPushButton *resetButton;
    QPushButton *okButton;
    QPushButton *cancelButton;
};

} // namespace AiChat

#endif // SETTINGSDIALOG_H
