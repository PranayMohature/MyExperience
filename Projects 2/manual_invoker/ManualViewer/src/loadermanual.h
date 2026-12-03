#ifndef LOADERMANUAL_H
#define LOADERMANUAL_H

#include <QObject>
#include <QMenu>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QCoreApplication>
#include <QFile>

class Loadermanual : public QObject
{
    Q_OBJECT
public:
    explicit Loadermanual(QMenu *manualMenu, QObject *parent =nullptr);
    void call_loadManuals(const QString &language);
    void loadFromJson(const QString &jsonPath, const QString &language);

private:
    QMenu *m_manualMenu;
    QJsonArray m_manuals;
};

#endif // LOADERMANUAL_H
