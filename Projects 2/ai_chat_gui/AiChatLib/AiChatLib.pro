QT       += core network widgets
CONFIG   += c++11

TARGET   = AiChatLib
TEMPLATE = lib
CONFIG  += staticlib

DEFINES += AICHATLIB_LIBRARY
CONFIG  += skip_target_version_ext

SOURCES += \
    appsettings.cpp \
    chatapiclient.cpp \
    chatbubblerenderer.cpp \
    chatwidget.cpp \
    settingsdialog.cpp \
    aichatfactory.cpp

HEADERS += \
    aichatlib_global.h \
    appsettings.h \
    chatapiclient.h \
    chattypes.h \
    chatbubblerenderer.h \
    chatwidget.h \
    settingsdialog.h \
    aichatfactory.h

DESTDIR = $$PWD/../lib

CONFIG(debug, debug|release) {
    TARGET = AiChatLib_d
} else {
    TARGET = AiChatLib
}

headers.files = $$HEADERS
headers.path  = $$PWD/../include/AiChatLib
INSTALLS += headers
