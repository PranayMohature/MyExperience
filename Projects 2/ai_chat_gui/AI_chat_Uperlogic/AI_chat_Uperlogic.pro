QT       += core gui network
greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

TARGET   = AI_chat_Uperlogic
TEMPLATE = app
CONFIG  += c++11

SOURCES += main.cpp

HEADERS +=

#-------------------------------------------------
# Link against AiChatLib
#-------------------------------------------------
LIBS_DIR    = $$PWD/../lib
INCLUDE_DIR = $$PWD/../AiChatLib

INCLUDEPATH += $$INCLUDE_DIR

CONFIG(debug, debug|release) {
    LIBS += -L$$LIBS_DIR -lAiChatLib_d
} else {
    LIBS += -L$$LIBS_DIR -lAiChatLib
}

#-------------------------------------------------
# Deploy to bin/
#-------------------------------------------------
DESTDIR = $$PWD/../bin

win32 {
    QMAKE_WINDEPLOYQT = $$shell_path(C:/Qt/Qt5.6.0/5.6/mingw49_32/bin/windeployqt.exe)
    OPENSSL_DIR       = $$shell_path(C:/Qt/Qt5.6.0/5.6/mingw49_32/bin)

    QMAKE_PRE_LINK += $$quote(if not exist \"$$shell_path($$DESTDIR)\" mkdir \"$$shell_path($$DESTDIR)\") $$escape_expand(\n\t)

    QMAKE_POST_LINK += $$QMAKE_WINDEPLOYQT \
        --release \
        --no-translations \
        --no-system-d3d-compiler \
        --no-opengl-sw \
        $$shell_path($$DESTDIR/$${TARGET}.exe)

    QMAKE_POST_LINK += $$escape_expand(\n\t) $$QMAKE_COPY \
        $$shell_path($$OPENSSL_DIR/libeay32.dll) \
        $$shell_path($$DESTDIR/)

    QMAKE_POST_LINK += $$escape_expand(\n\t) $$QMAKE_COPY \
        $$shell_path($$OPENSSL_DIR/ssleay32.dll) \
        $$shell_path($$DESTDIR/)
}
