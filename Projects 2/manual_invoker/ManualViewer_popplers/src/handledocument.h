#ifndef HANDLEDOCUMENT_H
#define HANDLEDOCUMENT_H

#include <QObject>
#include <QPdfDocument>
#include <QUrl>

class MainWindow;

class HandleDocument : public QObject
{
    Q_OBJECT
public:
    explicit HandleDocument(MainWindow *mainWindow,QPdfDocument *document,QObject *parent = nullptr);
    bool Call_openDocument(const QUrl &docLocation);

private:
    MainWindow *m_mainWindow;
    QPdfDocument *m_document;
    QString m_currentManualName;
};

#endif // HANDLEDOCUMENT_H
