#ifndef APPSETTINGS_H
#define APPSETTINGS_H

#include <QObject>
#include <QString>
#include "aichatlib_global.h"

namespace AiChat {

class AICHATLIB_EXPORT AppSettings : public QObject
{
    Q_OBJECT

public:
    enum ConfigLocation {
        NextToExe,          // portable: <exe_dir>/config.ini
        AppDataUperlogic    // %APPDATA%/Uperlogic/AiChat.ini
    };

    explicit AppSettings(QObject *parent = nullptr);
    ~AppSettings();

    // ---- Config location ----
    void           setConfigLocation(ConfigLocation loc);
    ConfigLocation configLocation() const;

    // ---- Getters ----
    QString apiKey()           const;
    QString appId()            const;
    QString apiUrl()           const;
    int     statusIntervalMs() const;
    bool    darkMode()         const;

    // ---- Setters ----
    void setApiKey(const QString &key);
    void setAppId(const QString &id);
    void setApiUrl(const QString &url);
    void setStatusIntervalMs(int ms);
    void setDarkMode(bool dark);

    // ---- Utility ----
    bool    isValid()          const;
    void    resetToDefaults();
    QString configFilePath()   const;

    // ---- Defaults (also used by "Reset to Defaults") ----
    static QString defaultApiKey();
    static QString defaultAppId();
    static QString defaultApiUrl();
    static int     defaultStatusIntervalMs();

    // ---- Static path helper ----
    static QString configFilePath(ConfigLocation loc);

signals:
    void settingsChanged();

private:
    void load();
    void save() const;

    QString        m_apiKey;
    QString        m_appId;
    QString        m_apiUrl;
    int            m_statusIntervalMs;
    bool           m_darkMode;
    ConfigLocation m_configLocation;
};

} // namespace AiChat

#endif // APPSETTINGS_H
