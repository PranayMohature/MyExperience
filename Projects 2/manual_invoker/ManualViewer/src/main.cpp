#include <QApplication>
#include "mainwindow.h"
#include "pdfanalyzer.h"
#include <QCommandLineParser>
#include <QDir>
#include <QDebug>
#include <windows.h>
#include <QCommandLineOption>


int main(int argc, char *argv[])
{
#ifdef Q_OS_WIN

    if (AttachConsole(ATTACH_PARENT_PROCESS)) {
        freopen("CONOUT$", "w", stdout);
        freopen("CONOUT$", "w", stderr);
    }
    #endif

    QApplication app(argc, argv);
    app.setApplicationName("ManualViewer");
    app.setApplicationVersion("1.0");

    QCommandLineParser parser;
    parser.setApplicationDescription("Manual Viewer Tool");
    parser.addHelpOption();
    parser.addVersionOption();

    // Define command line options
    QCommandLineOption parseOption({"p", "parse"}, "Parse PDF folder and generate JSON", "folder");
    QCommandLineOption outputOption({"o", "output"}, "Output JSON file path", "file");
    QCommandLineOption langOption({"l", "lang"}, "Language to display", "language");
    QCommandLineOption bookOption({"b", "bookid"}, "Book ID to display", "id");
    QCommandLineOption chapterOption({"c", "chapter"}, "Chapter to jump to", "chapter");
    QCommandLineOption manualInfoOption("manualinfo", "Load custom manuals JSON", "file");
    QCommandLineOption indexOption({"i", "index"}, "Index to jump to", "index");

    parser.addOption(parseOption);
    parser.addOption(outputOption);
    parser.addOption(langOption);
    parser.addOption(bookOption);
    parser.addOption(chapterOption);
    parser.addOption(manualInfoOption);
    parser.addOption(indexOption);

    parser.process(app);

    // Mode 1: Parse PDFs and generate JSON
    if (parser.isSet(parseOption)) {
        QString pdfFolder = QDir().absoluteFilePath(parser.value(parseOption));
        QString outputFile = parser.value(outputOption).isEmpty()
                                 ? QDir().absoluteFilePath("manuals.json")
                                 : QDir().absoluteFilePath(parser.value(outputOption));

        PdfAnalyzer analyzer;
        if (analyzer.generateManualsJson(pdfFolder, outputFile)) {
            qDebug() << "SUCCESS: JSON file created.";
            return 0;
        } else {
            qDebug() << "ERROR: Failed to generate JSON file";
            return 1;
        }
    }

    // Mode 3: Directly jump to specific location
    else if (parser.isSet(langOption) && parser.isSet(bookOption)) {
        MainWindow w;
        w.show();

        int chapterIndex = -1;
        int pageIndex = -1;

        if (parser.isSet(chapterOption)) {
            chapterIndex = parser.value(chapterOption).toInt();
        }
        else if (parser.isSet(indexOption)) {
            pageIndex = parser.value(indexOption).toInt();
        }
        w.handleCommandLineArguments(
            parser.value(langOption),
            parser.value(bookOption).toInt(),
            chapterIndex,
            pageIndex
            );
        return app.exec();
    }

    // Mode 4: Add new mode check before normal GUI mode
    else if (parser.isSet(manualInfoOption)) {
        MainWindow w;
        w.show();
        w.loadCustomManualsJson(parser.value(manualInfoOption));
        return app.exec();
    }

    // Mode 2: Normal GUI mode
    else {
        MainWindow w;
        w.show();
        return app.exec();
    }
}
