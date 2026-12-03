#include <QApplication>
#include <QDir>
#include <QLibrary>
#include <QMessageBox>
#include "mainwindow.h"
#include "translationhelper.h"

void setupEnvironment() {
    QString appDir = QApplication::applicationDirPath();

    QString binaryDir = appDir + "/binary";
    QDir dir(binaryDir);

    if (dir.exists()) {
        QApplication::addLibraryPath(binaryDir);
        qputenv("QT_PLUGIN_PATH", binaryDir.toUtf8());
        QString currentPath = qgetenv("PATH");
        QString newPath = binaryDir + ";" + currentPath;
        qputenv("PATH", newPath.toUtf8());
    }
}

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    a.setApplicationName("VersionChecker - 2.0.3");

    setupEnvironment();

    UTIL::TranslationHelper::instance().initialize(&a);

    MainWindow w;
    w.show();
    return a.exec();
}
