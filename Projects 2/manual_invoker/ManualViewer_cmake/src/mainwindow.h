#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QLineEdit>
#include <QPushButton>
#include <QToolBar>
#include <QPdfDocument>
//#include <QPdfView>
#include <QPdfPageSelector>
#include <QPdfSearchModel>
#include <QFileDialog>
#include <QMenu>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QShortcut>
#include <QWheelEvent>
#include <QKeyEvent>
#include <QProgressBar>
#include <QScrollArea>
#include <QLabel>
#include <QGraphicsScene>

#include "zoomselector.h"
#include "searchresultdelegate.h"
#include "loadermanual.h"
#include "chapterhandler.h"
#include "selectedmanual.h"
#include "handledocument.h"
#include "manualjsongenerator.h"
#include "displaymanual.h"
#include "handlesearch.h"
#include "navigator.h"
#include "pdfselectionhandler.h"
#include "popplerrenderer.h"


QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    void handleCommandLineArguments(const QString &language, int bookId, int chapterIndex,int pageIndex);
    void loadCustomManualsJson(const QString &jsonPath);
    ~MainWindow();


public slots:
    void open(const QUrl &docLocation);

private slots:
    void bookmarkSelected(const QModelIndex &index);
    void pageSelected(int page);
    void searchResultSelected(const QModelIndex &current);
    void jumpToChapterByIndex(int chapterIndex);
    void wheelEvent(QWheelEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;
    bool eventFilter(QObject *obj, QEvent *event);

    // Action handlers
    void on_actionLoad_PDF_triggered();
    void on_actionExit_triggered();
    void on_actionPrevious_triggered();
    void on_actionNext_triggered();

private:
    //ui components
    Ui::MainWindow *ui;
    QPdfDocument *m_document;
    PopplerRenderer *m_popplerRenderer;
    QGraphicsScene *m_pdfScene;
    QGraphicsPixmapItem *m_currentPageItem;
    QMap<int, QImage> m_pageCache;
    ZoomSelector *m_zoomSelector;
    QPdfPageSelector *m_pageSelector;
    QPdfSearchModel *m_searchModel;
    QLineEdit *m_searchField;
    QFileDialog *m_fileDialog = nullptr;
    QPdfView *m_pdfView;
    QMenu *m_manualMenu;
    QTimer* m_searchTimer;
    QLabel* m_searchStatus;
    QProgressBar* m_searchProgressBar;
    QLabel* m_searchStatusLabel;

    //handler components
    Loadermanual *m_manualLoader;
    ChapterHandler *m_handlechapter;
    SelectedManual *m_selectedManual;
    HandleDocument *m_handleDocument;
    ManualJsonGenerator *m_jsonGenerate;
    DisplayManual *m_displayManual;
    HandleSearch *m_handleSearch;
    Navigator* m_navigator;
    PdfSelectionHandler *m_selectionHandler;


    // Data members
    QJsonArray m_manuals;
    QMap<int, QString> m_langMap;
    QMap<int, QJsonObject> m_manualMap;
    QString m_currentManualName;
    QString m_customJsonPath;
    QString m_currentManualPath;

    // Initialization methods
    void setupUiComponents();
    void setupConnections();
    void loadManuals(const QString &language);
    void generateManualsJson();
    void updateVisibleResultsCount();
    void renderPage(int pageNumber);
    void centerPdfView();
    void resizeEvent(QResizeEvent *event);
    int m_currentBookId = -1;
};

#endif // MAINWINDOW_H
