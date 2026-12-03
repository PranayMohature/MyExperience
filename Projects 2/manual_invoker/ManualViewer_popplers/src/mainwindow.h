#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QLineEdit>
#include <QPushButton>
#include <QToolBar>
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
#include <QImage>
#include <QGraphicsScene>
#include <poppler-qt6.h>
#include <QGraphicsView>
#include <QStandardItemModel>
#include <QSortFilterProxyModel>
#include <QCloseEvent>
#include <QLocalServer>
#include <QLocalSocket>
#include <QSharedMemory>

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
#include "pageselector.h"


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
    void loadCustomManualsJson(const QString &jsonPath);
    int documentPageCount() const;
    void renderPage(int pageNumber);
    void instantSwitchToContinuousMode();
    void updateContinuousViewIncrementally();
    void handleCommandLineArguments(const QString &language, int bookId, int chapterIndex, int pageIndex, int jumpPage, const QString &key = "",const QString &prefixKey = "");
    ~MainWindow();

public slots:
    void open(const QUrl &docLocation);
    void highlightSearchResult(int page, const QString &searchText);

private slots:
    void bookmarkSelected(const QModelIndex &index);
    void pageSelected(int page);
    void searchResultSelected(const QModelIndex &current);
    void jumpToChapterByIndex(int chapterIndex);
    void wheelEvent(QWheelEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;
    bool eventFilter(QObject *obj, QEvent *event);
    void closeEvent(QCloseEvent *event) override;

    // Action handlers
    void on_actionLoad_PDF_triggered();
    void on_actionExit_triggered();
    void on_actionPrevious_triggered();
    void on_actionNext_triggered();
    void onPageUp();
    void onPageDown();

    // Mode switch
    void preCachePagesForContinuousMode(int centerPage);
    void loadVisibleRangeForContinuousMode();

    //Instance handler
    void handleNewConnection();
    void readIncomingMessage();

protected:
    void resizeEvent(QResizeEvent *event);

private:
    // UI components
    Ui::MainWindow *ui;
    QGraphicsScene *m_pdfScene;
    QGraphicsPixmapItem *m_currentPageItem;
    QVector<QImage> m_pageCache;
    ZoomSelector *m_zoomSelector;
    QLineEdit *m_searchField;
    QAction *m_actionContinuousScrolling;
    QMenu *m_manualMenu;
    QTimer* m_searchTimer;
    PageSelector *m_pageSelector;
    QProgressBar* m_searchProgressBar;
    QLabel* m_searchStatusLabel;
    bool m_isManualNavigation;

    // Poppler components
    Poppler::Document *m_popplerDocument;
    PopplerRenderer *m_popplerRenderer;
    QStandardItemModel *m_bookmarkModel;
    QStandardItemModel *m_searchModel;
    QSortFilterProxyModel *m_proxyModel;

    // Handler components
    Loadermanual *m_manualLoader;
    ChapterHandler *m_handlechapter;
    SelectedManual *m_selectedManual;
    HandleDocument *m_handleDocument;
    ManualJsonGenerator *m_jsonGenerate;
    DisplayManual *m_displayManual;
    HandleSearch *m_handleSearch;
    Navigator* m_navigator;
    PdfSelectionHandler *m_selectionHandler;
    QComboBox *m_languageComboBox;

    // Data members
    QJsonArray m_manuals;
    QMap<int, QString> m_langMap;
    QMap<int, QJsonObject> m_manualMap;
    QString m_currentManualName;
    QString m_customJsonPath;
    QString m_currentManualPath;
    int m_currentBookId;
    int m_currentPage;
    int m_lastPageBeforeLanguageSwitch;

    // Search highlighting
    QList<QRectF> m_currentSearchMatches;
    QString m_currentSearchText;
    int m_currentSearchPage;
    int m_activeSearchMatchIndex;

    // Continuous scrolling mode
    bool m_continuousMode;
    QVector<QGraphicsPixmapItem*> m_pageItems;
    qreal m_totalPdfHeight;
    QTimer *m_preRenderTimer;
    QHash<int, QImage> m_highlightedPages;


    // Initialization methods
    void setupUiComponents();
    void setupConnections();
    void toggleTocDock();
    void scrollToTop();
    void updateScrollBars();
    void centerPdfView();
    void clearSearchHighlights();
    void generateManualsJson();
    void setupHighDpiSupport();
    void updateVisibleResultsCount();
    void loadManuals(const QString &language);
    QIcon getThemeAwareIcon(const QString &iconPath);
    void highlightCurrentPageSearchResults(const QString &searchText);
    void drawSearchHighlights(QPainter *painter, const QImage &image, int page);
    QRectF documentToViewport(const QRectF &documentRect, const QImage &image) const;
    int extractBookIdFromPath(const QString &filePath);
    void loadManualByBookIdAndLanguage(int bookId, const QString &language);
    void updateLanguageComboBox(const QString &language);

    //application Instance and save status
    QLocalServer *m_localServer;
    QString m_serverName;
    void loadSettings();
    void saveSettings();

    // Methods for continuous scrolling
    void toggleContinuousMode();
    void renderAllPagesForScrolling();
    void clearPageItems();
    void updateContinuousView();
    void preRenderPagesForContinuousMode();
    void adjustContinuousViewForPageChange(int page);
    void renderPageIfNeeded(int page, qreal zoomFactor);
    QImage applySearchHighlightsToImage(int page, const QImage &baseImage);
    void highlightSearchResultOnCachedPage(int page, const QString &searchText);

    void setupContinuousViewInitialPages(int centerPage);
    QList<int> getVisiblePagesInViewport() const;
    void setupContinuousModeAfterLoad();
    void expandAndHighlightChapter(int pageNumber);
    QModelIndex findChapterByPage(int pageNumber, const QModelIndex &parent = QModelIndex());
    QModelIndex findContainingChapter(int pageNumber);
    void highlightBookmarkDirectly(const QModelIndex &index);
    bool m_isZooming;
    bool m_isSwitchingToContinuous;
    int m_continuousSwitchCenterPage;
    QTimer *m_backgroundCacheTimer;
    QSet<int> m_cachedPagesForContinuous;

    // Added new methods for Poppler
    void loadBookmarks();
    void showPage(const QImage &image);

    // Cleanup helpers
    void cleanupGraphicsView();
    void stopAllTimers();
    void disconnectAllSignals();

};

#endif // MAINWINDOW_H
