#include "appsettings.h"

#include <QSettings>
#include <QCoreApplication>
#include <QDir>
#include <QStandardPaths>
#include <QFileInfo>

namespace AiChat {

// ------------------------------------------------------------------
//  Defaults (baked-in so a fresh install works out of the box)
// ------------------------------------------------------------------
QString AppSettings::defaultApiKey()
{
    return QStringLiteral(
        "fastgpt-kEOF6ogQNXbvP9SOZhCimxi1juFHVU5BQvTV4rIuMH5FZDDhEvEbouarqKiizcY");
}

QString AppSettings::defaultAppId()
{
    return QStringLiteral("6a0532d916010143fb536a1d");
}

QString AppSettings::defaultApiUrl()
{
    return QStringLiteral("https://cloud.fastgpt.io/api/v2/chat/completions");
}

int AppSettings::defaultStatusIntervalMs()
{
    return 30000;
}

// ------------------------------------------------------------------
//  Static path helper
// ------------------------------------------------------------------
QString AppSettings::configFilePath(ConfigLocation loc)
{
    switch (loc) {
    case AppDataUperlogic: {
        // %APPDATA%/Uperlogic/AiChat.ini
        QString dir = QStandardPaths::writableLocation(
                          QStandardPaths::AppDataLocation);
        // Qt 5.6 sometimes returns "" if appName not set; fall back manually
        if (dir.isEmpty()) {
            const QString appData = qgetenv("APPDATA");
            dir = appData + "/Uperlogic";
        }
        // QStandardPaths may append appName; normalize to a stable path
        QDir d(dir);
        if (!d.exists()) d.mkpath(".");
        return d.absoluteFilePath("AiChat.ini");
    }
    case NextToExe:
    default: {
        // <exe_dir>/config.ini
        return QCoreApplication::applicationDirPath()
             + QLatin1String("/config.ini");
    }
    }
}

// ------------------------------------------------------------------
//  Construction
// ------------------------------------------------------------------
AppSettings::AppSettings(QObject *parent)
    : QObject(parent)
    , m_apiKey(defaultApiKey())
    , m_appId(defaultAppId())
    , m_apiUrl(defaultApiUrl())
    , m_statusIntervalMs(defaultStatusIntervalMs())
    , m_darkMode(false)
    , m_configLocation(NextToExe)
{
    // If an ini exists next to the exe, honour that first
    const QString nextToExe = configFilePath(NextToExe);
    const QString appData   = configFilePath(AppDataUperlogic);

    if (QFileInfo(nextToExe).exists()) {
        m_configLocation = NextToExe;
    } else if (QFileInfo(appData).exists()) {
        m_configLocation = AppDataUperlogic;
    } else {
        m_configLocation = NextToExe; // default for new installs
    }

    load();
}

AppSettings::~AppSettings()
{
}

// ------------------------------------------------------------------
//  Config location
// ------------------------------------------------------------------
void AppSettings::setConfigLocation(ConfigLocation loc)
{
    if (m_configLocation == loc) return;
    m_configLocation = loc;
    save();
    emit settingsChanged();
}

AppSettings::ConfigLocation AppSettings::configLocation() const
{
    return m_configLocation;
}

// ------------------------------------------------------------------
//  Getters
// ------------------------------------------------------------------
QString AppSettings::apiKey()           const { return m_apiKey; }
QString AppSettings::appId()            const { return m_appId; }
QString AppSettings::apiUrl()           const { return m_apiUrl; }
int     AppSettings::statusIntervalMs() const { return m_statusIntervalMs; }
bool    AppSettings::darkMode()         const { return m_darkMode; }

// ------------------------------------------------------------------
//  Setters (persist on every change)
// ------------------------------------------------------------------
void AppSettings::setApiKey(const QString &key)
{
    if (m_apiKey == key) return;
    m_apiKey = key;
    save();
    emit settingsChanged();
}

void AppSettings::setAppId(const QString &id)
{
    if (m_appId == id) return;
    m_appId = id;
    save();
    emit settingsChanged();
}

void AppSettings::setApiUrl(const QString &url)
{
    if (m_apiUrl == url) return;
    m_apiUrl = url;
    save();
    emit settingsChanged();
}

void AppSettings::setStatusIntervalMs(int ms)
{
    if (ms < 1000) ms = 1000;
    if (m_statusIntervalMs == ms) return;
    m_statusIntervalMs = ms;
    save();
    emit settingsChanged();
}

void AppSettings::setDarkMode(bool dark)
{
    if (m_darkMode == dark) return;
    m_darkMode = dark;
    save();
    emit settingsChanged();
}

// ------------------------------------------------------------------
//  Utility
// ------------------------------------------------------------------
bool AppSettings::isValid() const
{
    return !m_apiKey.isEmpty()
        && !m_appId.isEmpty()
        && !m_apiUrl.isEmpty();
}

void AppSettings::resetToDefaults()
{
    m_apiKey           = defaultApiKey();
    m_appId            = defaultAppId();
    m_apiUrl           = defaultApiUrl();
    m_statusIntervalMs = defaultStatusIntervalMs();
    m_darkMode         = true;
    save();
    emit settingsChanged();
}

QString AppSettings::configFilePath() const
{
    return configFilePath(m_configLocation);
}

// ------------------------------------------------------------------
//  Internals
// ------------------------------------------------------------------
void AppSettings::load()
{
    QSettings s(configFilePath(), QSettings::IniFormat);

    m_apiKey           = s.value("api/key",              m_apiKey).toString();
    m_appId            = s.value("api/appId",            m_appId).toString();
    m_apiUrl           = s.value("api/url",              m_apiUrl).toString();
    m_statusIntervalMs = s.value("api/statusIntervalMs", m_statusIntervalMs).toInt();
    m_darkMode         = s.value("ui/darkMode",          m_darkMode).toBool();

    if (m_statusIntervalMs < 1000)
        m_statusIntervalMs = defaultStatusIntervalMs();
}

void AppSettings::save() const
{
    QSettings s(configFilePath(), QSettings::IniFormat);

    s.setValue("api/key",              m_apiKey);
    s.setValue("api/appId",            m_appId);
    s.setValue("api/url",              m_apiUrl);
    s.setValue("api/statusIntervalMs", m_statusIntervalMs);
    s.setValue("ui/darkMode",          m_darkMode);

    s.sync();
}

} // namespace AiChat
