#ifndef UTIL_TRANSLATIONHELPER_H
#define UTIL_TRANSLATIONHELPER_H

#include <QObject>
#include <QTranslator>
#include <QApplication>
#include <QSettings>
#include <QCoreApplication>
#include <QDir>
#include <QMap>
#include <QStringList>

namespace UTIL {

class TranslationHelper : public QObject
{
    Q_OBJECT

public:
    // ── singleton access ────
    static TranslationHelper& instance()
    {
        static TranslationHelper helper;
        return helper;
    }

    // ── initialisation ─────
    void initialize(QApplication* app)
    {
        app_ = app;
        const QString saved = loadSavedLocale();
        applyLocale(saved, /*saveToSettings=*/false);
    }

    // ── query ────
    QString currentLocale() const { return currentLocale_; }
    QStringList availableLanguages() const
    {
        QStringList result;
        result << "en";

        if (!app_) return result;

        const QString dir = QCoreApplication::applicationDirPath();
        const QStringList qmFiles =
            QDir(dir).entryList({"version_checker_*.qm"}, QDir::Files);

        for (const QString& file : qmFiles) {
            QString locale = file;
            locale.remove(0, QString("version_checker_").length());
            locale.chop(3);
            if (!locale.isEmpty() && locale != "en") {
                result << locale;
            }
        }

        return result;
    }


    QString languageDisplayName(const QString& locale) const
    {
        static const QMap<QString,QString> names = {
            { "en",    "English"              },
            { "zh_CN", "\u7b80\u4f53\u4e2d\u6587"               },  // 简体中文
            { "zh_TW", "\u7e41\u9ad4\u4e2d\u6587 (\u53f0\u7063)" },  // 繁體中文 (台灣)
            { "fr",    "Fran\u00e7ais"        },                      // Français
        };
        return names.value(locale, locale);
    }

public slots:

    void switchLanguage(const QString& locale)
    {
        if (locale == currentLocale_)
            return;
        applyLocale(locale, /*saveToSettings=*/true);
        emit languageChanged(locale);
    }

signals:

    void languageChanged(const QString& locale);

private:
    // ── private constructor (singleton) ─
    explicit TranslationHelper(QObject* parent = nullptr)
        : QObject(parent), app_(nullptr)
    {}
    TranslationHelper(const TranslationHelper&)            = delete;
    TranslationHelper& operator=(const TranslationHelper&) = delete;

    // ── internal helpers ───
    void applyLocale(const QString& locale, bool saveToSettings)
    {
        if (app_ && translatorInstalled_) {
            app_->removeTranslator(&translator_);
            translatorInstalled_ = false;
        }

        bool loaded = false;

        if (locale != "en") {
            const QString qmName =
                QString("version_checker_%1.qm").arg(locale);
            const QString qmPath =
                QCoreApplication::applicationDirPath() + "/" + qmName;

            if (translator_.load(qmPath)) {
                loaded = true;
            } else {
                loaded = translator_.load(qmName);
            }

            if (loaded && app_) {
                app_->installTranslator(&translator_);
                translatorInstalled_ = true;
                currentLocale_ = locale;
            } else {

                currentLocale_ = "en";
            }
        } else {

            currentLocale_ = "en";
        }

        if (saveToSettings)
            saveLocale(currentLocale_);
    }

    void saveLocale(const QString& locale)
    {
        QSettings settings("SoftwareVersionSystem", "VersionChecker");
        settings.setValue("language/locale", locale);
    }

    QString loadSavedLocale() const
    {
        QSettings settings("SoftwareVersionSystem", "VersionChecker");
        return settings.value("language/locale", "en").toString();
    }

    // ── members ───
    QApplication* app_   { nullptr };
    QTranslator   translator_;
    QString       currentLocale_  { "en" };
    bool          translatorInstalled_{ false };
};

} // namespace UTIL

#endif // UTIL_TRANSLATIONHELPER_H
