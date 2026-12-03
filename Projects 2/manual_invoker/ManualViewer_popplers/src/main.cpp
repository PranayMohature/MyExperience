#include <QApplication>
#include "mainwindow.h"
#include "pdfanalyzer.h"
#include <QCommandLineParser>
#include <QDir>
#include <QDebug>
#include <QTimer>
#include <windows.h>
#include <QCommandLineOption>
#include <QLibraryInfo>
#include <QStyleFactory>
#include <QSharedMemory>
#include <QLocalSocket>
#include <QMessageBox>
#include <QCryptographicHash>

int main(int argc, char *argv[])
{
#ifdef Q_OS_WIN
    if (AttachConsole(ATTACH_PARENT_PROCESS)) {
        freopen("CONOUT$", "w", stdout);
        freopen("CONOUT$", "w", stderr);
    }
#endif

    QCoreApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
    QCoreApplication::setAttribute(Qt::AA_UseHighDpiPixmaps);
    QCoreApplication::setAttribute(Qt::AA_Use96Dpi);

#if QT_VERSION >= QT_VERSION_CHECK(5, 14, 0)
    QGuiApplication::setHighDpiScaleFactorRoundingPolicy(
        Qt::HighDpiScaleFactorRoundingPolicy::RoundPreferFloor
        );
#endif

    QApplication app(argc, argv);
    app.setApplicationName("ManualViewer");
    app.setApplicationVersion("2.0.13");

    // Unique configuration path hashing to isolate QSettings data pools
    QString exePath = QCoreApplication::applicationDirPath();
    QString pathHash = QString(QCryptographicHash::hash(exePath.toUtf8(), QCryptographicHash::Md5).toHex());
    app.setOrganizationName("ManualViewerSuite_" + pathHash);
    app.setOrganizationDomain("manualviewer.internal");

    // Build installation-specific server name (must match MainWindow constructor)
    QString serverName = "ManualViewerInstance_" + pathHash;

    // Check for existing instance with installation-specific shared memory
    QString sharedMemoryKey = "ManualViewerSingleInstance_" + pathHash;
    QSharedMemory sharedMemory(sharedMemoryKey);
    bool isFirstInstance = sharedMemory.create(1);

    if (!isFirstInstance) {
        if (sharedMemory.error() == QSharedMemory::AlreadyExists) {
            sharedMemory.attach();
        }
    }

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
    QCommandLineOption jsonOption({"j", "json"}, "Load custom manuals JSON", "file");
    QCommandLineOption indexOption({"i", "index"}, "Index to jump to", "index");
    QCommandLineOption keyOption({"k", "key"}, "Jump to specific key/title", "keyword");
    QCommandLineOption jumpPageOption({"jp", "jumppage"}, "Jump directly to page number", "page");
    QCommandLineOption prefixKeyOption({"pk", "prefixkey"}, "Find title matching from beginning", "prefix");

    parser.addOption(parseOption);
    parser.addOption(outputOption);
    parser.addOption(langOption);
    parser.addOption(bookOption);
    parser.addOption(chapterOption);
    parser.addOption(jsonOption);
    parser.addOption(indexOption);
    parser.addOption(keyOption);
    parser.addOption(jumpPageOption);
    parser.addOption(prefixKeyOption);

    parser.process(app);

    // Mode 1: Parse PDFs and generate JSON (always allowed, even if instance exists)
    if (parser.isSet(parseOption)) {
        QString pdfFolder = QDir().absoluteFilePath(parser.value(parseOption));
        QString outputFile = parser.value(outputOption).isEmpty()
                                 ? QDir().absoluteFilePath("manuals.json")
                                 : QDir().absoluteFilePath(parser.value(outputOption));

        PdfAnalyzer analyzer;
        if (analyzer.generateManualsJson(pdfFolder, outputFile)) {
            qDebug() << "SUCCESS: JSON file created at" << outputFile;
            return 0;
        } else {
            qDebug() << "ERROR: Failed to generate JSON file";
            return 1;
        }
    }

    QString keyValue;
    if (parser.isSet(keyOption)) {
        keyValue = parser.value(keyOption);
    }

    if (!isFirstInstance) {
        QString message;

        if (parser.isSet(langOption) && parser.isSet(bookOption)) {
            QString lang = parser.value(langOption);
            int bookId = parser.value(bookOption).toInt();
            int chapter = parser.isSet(chapterOption) ? parser.value(chapterOption).toInt() : -1;
            int index = parser.isSet(indexOption) ? parser.value(indexOption).toInt() : -1;
            int jumpPage = parser.isSet(jumpPageOption) ? parser.value(jumpPageOption).toInt() : -1;
            QString key = parser.isSet(keyOption) ? parser.value(keyOption) : "";
            QString prefixKeyValue = parser.isSet(prefixKeyOption) ? parser.value(prefixKeyOption) : "";

            message = QString("%1|%2|%3|%4|%5|%6|%7").arg(lang).arg(bookId).arg(chapter).arg(index).arg(jumpPage).arg(key, prefixKeyValue);
        }
        else if (parser.isSet(jsonOption)) {
            QString jsonPath = parser.value(jsonOption);
            message = QString("JSON|%1|-1|-1").arg(jsonPath);
        }

        if (!message.isEmpty()) {
            QLocalSocket socket;
            // FIX: Use installation-specific server name
            socket.connectToServer(serverName);

            if (socket.waitForConnected(1000)) {
                socket.write(message.toUtf8());
                socket.flush();
                socket.waitForBytesWritten(1000);
                socket.waitForReadyRead(100);
                socket.disconnectFromServer();

                qDebug() << "Sent command to existing instance";
                return 0;
            } else {
                qDebug() << "Failed to connect to server:" << serverName;
            }
        }

        qDebug() << "ManualViewer is already running";
        return 0;
    }

    // Mode 2: First instance - create main window
    MainWindow *mainWindow = new MainWindow();
    mainWindow->show();

    // Mode 3 : Handle navigation command for first instance
    if (parser.isSet(langOption) && parser.isSet(bookOption)) {
        QString langValue = parser.value(langOption);
        int bookIdValue = parser.value(bookOption).toInt();
        int chapterValue = parser.isSet(chapterOption) ? parser.value(chapterOption).toInt() : -1;
        int indexValue = parser.isSet(indexOption) ? parser.value(indexOption).toInt() : -1;
        int jumpPageValue = parser.isSet(jumpPageOption) ? parser.value(jumpPageOption).toInt() : -1;
        QString keyValue = parser.isSet(keyOption) ? parser.value(keyOption) : "";
        QString prefixKeyValue = parser.isSet(prefixKeyOption) ? parser.value(prefixKeyOption) : "";

        QTimer::singleShot(100, mainWindow, [mainWindow, langValue, bookIdValue, chapterValue, indexValue, jumpPageValue, keyValue, prefixKeyValue]() {
            mainWindow->handleCommandLineArguments(langValue, bookIdValue, chapterValue, indexValue, jumpPageValue, keyValue, prefixKeyValue);
        });
    }

    // Mode 4: Handle JSON loading for first instance
    else if (parser.isSet(jsonOption)) {
        QString jsonValue = parser.value(jsonOption);
        QTimer::singleShot(100, mainWindow, [mainWindow, jsonValue]() {
            mainWindow->loadCustomManualsJson(jsonValue);
        });
    }

    int result = app.exec();
    return result;
    delete mainWindow;
}
