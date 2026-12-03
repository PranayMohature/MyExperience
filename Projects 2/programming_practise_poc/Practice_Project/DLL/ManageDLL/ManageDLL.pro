#-------------------------------------------------
#
# Project created by QtCreator 2025-02-24T11:00:32
#
#-------------------------------------------------

QT       += core gui
greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

TARGET = ManageDLL
TEMPLATE = app

SOURCES += main.cpp\
           mainwindow.cpp \
           managedll.cpp \
           employeeoperations.cpp \
    employeefilterproxymodel.cpp

HEADERS  += mainwindow.h \
            managedll.h \
            employeeoperations.h \
    employeefilterproxymodel.h

FORMS    += mainwindow.ui

#EXE to bin
DESTDIR = $$PWD/../bin

# Link EmployeeData DLL from bin
INCLUDEPATH += $$PWD/../EmployeeData
DEPENDPATH  += $$PWD/../EmployeeData

