#include "mainwindow.h"

#include <QApplication>

#ifdef EXE_WITH_CONSOLE
int WinMain(int argc, char *argv[])
#else
int main(int argc, char *argv[])
#endif
{
    QApplication a(argc, argv);
    MainWindow w;
    w.show();
    return a.exec();
}
