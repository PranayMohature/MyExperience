#-------------------------------------------------
#
# Project created by QtCreator 2025-03-19T10:09:24
#
#-------------------------------------------------

QT       += core gui widgets pdf pdfwidgets

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

QMAKE_LFLAGS += -static

TARGET = ManualViewer
TEMPLATE = app

SOURCES += src/main.cpp\
           src/chapterhandler.cpp \
           src/displaymanual.cpp \
           src/handledocument.cpp \
           src/handlesearch.cpp \
           src/loadermanual.cpp \
           src/mainwindow.cpp \
           src/manualjsongenerator.cpp \
           src/navigator.cpp \
           src/pdfanalyzer.cpp \
           src/pdfselectionhandler.cpp \
           src/selectedmanual.cpp \
           src/zoomselector.cpp \
           src/searchresultdelegate.cpp

HEADERS  += src/mainwindow.h \
            src/chapterhandler.h \
            src/displaymanual.h \
            src/handledocument.h \
            src/handlesearch.h \
            src/loadermanual.h \
            src/manualjsongenerator.h \
            src/navigator.h \
            src/pdfanalyzer.h \
            src/pdfselectionhandler.h \
            src/selectedmanual.h \
            src/zoomselector.h \
            src/searchresultdelegate.h

FORMS    += src/mainwindow.ui

RESOURCES += \
           resources.qrc

# Define destination directory for binaries
DESTDIR = $$PWD/bin

# # Copy config.json to BIN
configJson.files = config.json
configJson.path = $$DESTDIR
COPIES += configJson

MANUALS_SRC = $$PWD/manuals
MANUALS_DST = $$PWD/bin/manuals
RC_FILE = app_icon.rc

win32{
    QMAKE_POST_LINK += cmd /c "rmdir /s /q \"$$MANUALS_DST\" & mkdir \"$$MANUALS_DST\" & xcopy /E /I /Y \"$$MANUALS_SRC\" \"$$MANUALS_DST\\\""
    QMAKE_EXTRA_TARGETS += deploy
}





