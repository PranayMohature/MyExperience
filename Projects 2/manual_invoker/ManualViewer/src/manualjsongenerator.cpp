#include "manualjsongenerator.h"

ManualJsonGenerator::ManualJsonGenerator(QObject *parent)
    : QObject{parent}
{}

void ManualJsonGenerator::Call_generateManualsJson()
{
    PdfAnalyzer analyzer;
    QString manualsPath = QCoreApplication::applicationDirPath() + "/manuals";
    QString outputPath = QCoreApplication::applicationDirPath() + "/manuals.json";
    analyzer.generateManualsJson(manualsPath, outputPath);
}
