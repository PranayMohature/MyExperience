#-------------------------------------------------
#
# Project created by QtCreator 2025-02-21T10:35:50
#
#-------------------------------------------------

TEMPLATE = app
TARGET = Team_Members
INCLUDEPATH += $$PWD/src

QT += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

SOURCES += \
    src/main.cpp \
    src/mainwindow.cpp \
    src/employee.cpp

HEADERS += \
    src/mainwindow.h \
    src/employee.h

FORMS += \
    src/mainwindow.ui

# Output executable and store JSON in bin folder
DESTDIR = $$PWD/bin

