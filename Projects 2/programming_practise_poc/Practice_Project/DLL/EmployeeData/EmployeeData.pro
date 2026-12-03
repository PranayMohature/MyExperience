#-------------------------------------------------
#
# Project created by QtCreator 2025-02-24T11:23:52
#
#-------------------------------------------------

QT       -= gui
QT       += core

TARGET = EmployeeData
TEMPLATE = lib

DEFINES += EMPLOYEEDATA_LIBRARY

SOURCES += employeedata.cpp \
    dll_export.cpp
HEADERS += employeedata.h employeedata_global.h \
           dll_export.h

#DLL goes to bin
DESTDIR = $$PWD/../bin
win32:!CONFIG(static, staticlib) {
    DESTDIR_LIB = $$PWD/../lib
}

CONFIG += dll
win32: TARGET_EXT = .dll




