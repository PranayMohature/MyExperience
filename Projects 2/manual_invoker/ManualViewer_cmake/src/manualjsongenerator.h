#ifndef MANUALJSONGENERATOR_H
#define MANUALJSONGENERATOR_H

#include <QObject>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include "pdfanalyzer.h"

class ManualJsonGenerator : public QObject
{
    Q_OBJECT
public:
    explicit ManualJsonGenerator(QObject *parent = nullptr);
    void Call_generateManualsJson();


private:
    QMap<int, QJsonObject> m_manualMap;
};

#endif // MANUALJSONGENERATOR_H
