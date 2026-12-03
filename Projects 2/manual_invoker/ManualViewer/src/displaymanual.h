#ifndef DISPLAYMANUAL_H
#define DISPLAYMANUAL_H

#include <QObject>
#include <QPdfDocument>
#include <QMap>
#include <QJsonObject>
#include <QString>

class DisplayManual : public QObject
{
    Q_OBJECT
public:
    explicit DisplayManual(QPdfDocument *document, QObject *parent = nullptr);

    bool displayManual(int langtype, int bookid, int index);
    void setMaps(const QMap<int, QString>& langMap, const QMap<int, QJsonObject>& manualMap);

    // Add signals for navigation
signals:
    void manualDisplayed(int bookId);
    void manualDisplayFailed(const QString& error);
    void navigateToChapter(const QString& chapterText);
    void navigateToPage(int page);

private:
    QPdfDocument* m_document;
    QMap<int, QString> m_langMap;
    QMap<int, QJsonObject> m_manualMap;
};

#endif // DISPLAYMANUAL_H
