QT       += core gui widgets serialport

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

QMAKE_LFLAGS += -static

TARGET = RTDTC_Tool
TEMPLATE = app

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

DEFINES += EXE_WITH_CONSOLE
contains(DEFINES, EXE_WITH_CONSOLE){
    CONFIG += console
}

SOURCES += src/main.cpp \
           src/mainwindow.cpp

HEADERS += src/mainwindow.h

FORMS += src/mainwindow.ui

DESTDIR = $$PWD/bin
