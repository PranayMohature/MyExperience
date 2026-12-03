#include "mainwindow.h"
#include "../ui_mainwindow.h"
#include <QMessageBox>
#include <QStandardPaths>
#include <QPdfBookmarkModel>
#include <QPdfPageNavigator>
#include <QShortcut>
#include <QFile>
#include <QAction>
#include <QDebug>
#include <QTimer>
#include <QToolButton>
#include <QLabel>
#include <QImage>
#include <QGraphicsPixmapItem>
#include <QStandardItem>
#include <poppler-qt6.h>
#include <QScrollBar>
#include <QSortFilterProxyModel>
#include <QApplication>
#include <QSettings>
#include <QMenu>
#include <QElapsedTimer>
#include <QDesktopServices>
#include <QPropertyAnimation>
#include <QGraphicsOpacityEffect>
#include <QCryptographicHash>


MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow),
    m_popplerDocument(nullptr),
    m_popplerRenderer(nullptr),
    m_bookmarkModel(new QStandardItemModel(this)),
    m_searchModel(new QStandardItemModel(this)),
    m_proxyModel(new QSortFilterProxyModel(this)),
    m_searchField(new QLineEdit(this)),
    m_manualMenu(new QMenu(this)),
    m_searchTimer(new QTimer(this)),
    m_pdfScene(nullptr),
    m_currentPageItem(nullptr),
    m_languageComboBox(nullptr),
    m_currentBookId(-1),
    m_currentPage(0),
    m_currentSearchPage(-1),
    m_activeSearchMatchIndex(-1),
    m_pageCache(),
    m_continuousMode(false),
    m_totalPdfHeight(0),
    m_preRenderTimer(new QTimer(this)),
    m_isSwitchingToContinuous(false),
    m_continuousSwitchCenterPage(0),
    m_backgroundCacheTimer(nullptr),
    m_localServer(nullptr),
    m_serverName("ManualViewerInstance_" + QString(QCryptographicHash::hash(QCoreApplication::applicationDirPath().toUtf8(), QCryptographicHash::Md5).toHex())),
    m_isManualNavigation(false),
    m_isZooming(false)
{
    ui->setupUi(this);

    // Initialize High DPI support
    setupHighDpiSupport();
    // Initialize core components
    m_popplerRenderer = new PopplerRenderer(this);
    m_pdfScene = new QGraphicsScene(this);

    // Initialize handlers - all parented to 'this'
    m_handleSearch = new HandleSearch(ui->graphicsView, this);
    m_selectionHandler = new PdfSelectionHandler(ui->graphicsView, this);
    m_handlechapter = new ChapterHandler(ui->graphicsView, this);
    m_handleDocument = new HandleDocument(this, nullptr, this);
    m_displayManual = new DisplayManual(nullptr, this);
    m_navigator = new Navigator(this);
    m_selectedManual = new SelectedManual(this, this);
    m_manualLoader = new Loadermanual(m_manualMenu, this);
    m_jsonGenerate = new ManualJsonGenerator(this);
    m_zoomSelector = new ZoomSelector(this);

    // Set up PDF view
    ui->graphicsView->setScene(m_pdfScene);
    ui->graphicsView->setRenderHints(QPainter::Antialiasing |
                                     QPainter::SmoothPixmapTransform |
                                     QPainter::TextAntialiasing |
                                     QPainter::LosslessImageRendering);
    ui->graphicsView->setAlignment(Qt::AlignTop | Qt::AlignCenter);
    ui->graphicsView->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    ui->graphicsView->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    ui->graphicsView->viewport()->installEventFilter(this);

    m_searchTimer->setSingleShot(true);
    m_searchTimer->setInterval(800);

    setupUiComponents();
    setupConnections();
    loadSettings();

    ui->actionContinuousScroll->setChecked(m_continuousMode);
    loadManuals("eng");

    //Setup local server for single instance communication
    m_localServer = new QLocalServer(this);
    QLocalServer::removeServer(m_serverName);

    if (m_localServer->listen(m_serverName)) {
        connect(m_localServer, &QLocalServer::newConnection,
                this, &MainWindow::handleNewConnection);
    }
}

void MainWindow::setupUiComponents()
{
    ui->tocDock->setWindowTitle(tr("Chapter List"));
    connect(ui->graphicsView->verticalScrollBar(), &QScrollBar::valueChanged,
            this, [this]() {
                if (m_continuousMode && !m_isSwitchingToContinuous && !m_isManualNavigation && !m_isZooming){
                    loadVisibleRangeForContinuousMode();

                    int scrollPos = ui->graphicsView->verticalScrollBar()->value();
                    int detectedPage = 0;

                    for (int i = 0; i < m_pageItems.size(); ++i) {
                        QGraphicsPixmapItem *pageItem = m_pageItems[i];
                        if (pageItem && pageItem->isVisible()) {
                            qreal pageTop = pageItem->pos().y();
                            qreal pageBottom = pageTop + pageItem->boundingRect().height();

                            if (scrollPos >= pageTop && scrollPos < pageBottom) {
                                detectedPage = i;
                                break;
                            }
                            else if (scrollPos >= pageTop) {
                                detectedPage = i;
                            }
                        }
                    }

                    if (detectedPage != m_currentPage) {
                        m_currentPage = detectedPage;

                        if (m_pageSelector && !m_pageSelector->hasFocus()) {
                            m_pageSelector->blockSignals(true);
                            m_pageSelector->setCurrentPage(detectedPage);
                            m_pageSelector->blockSignals(false);
                        }

                        if (m_navigator) {
                            m_navigator->setCurrentPage(detectedPage);
                        }
                        if (m_selectionHandler) {
                            m_selectionHandler->setCurrentPage(detectedPage);
                        }
                        if (m_proxyModel->sourceModel() != m_searchModel || m_searchField->text().isEmpty()) {
                            expandAndHighlightChapter(detectedPage);
                        }
                    }
                }
                if (m_selectionHandler) {
                    m_pdfScene->update();
                }
            });

    // ui->graphicsView->setStyleSheet(
    //     "QGraphicsView { "
    //     "    background-color: #808080; "
    //     "    padding: 5px; "
    //     "}"
    // );

    m_preRenderTimer->setInterval(30);
    m_preRenderTimer->setSingleShot(false);
    connect(m_preRenderTimer, &QTimer::timeout, this, &MainWindow::preRenderPagesForContinuousMode);

    connect(m_popplerRenderer, &PopplerRenderer::documentLoaded, this, [this](bool success) {
        if (success && !m_continuousMode) {
            m_preRenderTimer->start();
        }
    });

    m_zoomSelector->setFixedWidth(100);
    ui->toolBar->insertWidget(ui->actionZoom_In, m_zoomSelector);
    connect(m_zoomSelector, &ZoomSelector::zoomModeChanged, this, [this](QPdfView::ZoomMode mode) {

        if (mode == QPdfView::ZoomMode::FitInView) {
            if (m_continuousMode) {
                if (m_popplerDocument && m_currentPage >= 0 && m_currentPage < m_popplerDocument->numPages()) {
                    if (m_isZooming) return;
                    m_isZooming = true;

                    QSizeF pageSize = m_popplerRenderer->getPageSize(m_currentPage);
                    if (!pageSize.isEmpty() && pageSize.width() > 0 && pageSize.height() > 0) {
                        QRectF viewRect = ui->graphicsView->viewport()->rect();

                        qreal zoomWidth = viewRect.width() / pageSize.width();
                        qreal zoomHeight = viewRect.height() / pageSize.height();
                        qreal newZoom = qMin(zoomWidth, zoomHeight);
                        newZoom = qBound(0.2, newZoom, 1.0);

                        int currentScrollPos = ui->graphicsView->verticalScrollBar()->value();
                        qreal scrollRatio = (m_totalPdfHeight > 0) ?
                                                static_cast<qreal>(currentScrollPos) / m_totalPdfHeight : 0;

                        for (int i = 0; i < m_pageCache.size(); ++i) {
                            m_pageCache[i] = QImage();
                        }

                        m_zoomSelector->setZoomMode(QPdfView::ZoomMode::Custom);
                        m_zoomSelector->setZoomFactor(newZoom);

                        renderAllPagesForScrolling();
                        ui->graphicsView->horizontalScrollBar()->setValue(0);

                        if (m_totalPdfHeight > 0 && ui->graphicsView->verticalScrollBar()) {
                            int newScrollPos = static_cast<int>(scrollRatio * m_totalPdfHeight);
                            newScrollPos = qBound(0, newScrollPos,
                                                  ui->graphicsView->verticalScrollBar()->maximum());
                            ui->graphicsView->verticalScrollBar()->setValue(newScrollPos);
                        }

                        // Center the current page in viewport
                        QTimer::singleShot(50, this, [this]() {
                            if (m_currentPage < m_pageItems.size() && m_pageItems[m_currentPage]) {
                                QGraphicsPixmapItem *currentItem = m_pageItems[m_currentPage];
                                if (currentItem) {
                                    QRectF viewRect = ui->graphicsView->viewport()->rect();
                                    QRectF pageRect = currentItem->boundingRect();
                                    QPointF pagePos = currentItem->pos();

                                    // Center horizontally
                                    qreal pageCenterX = pagePos.x() + (pageRect.width() / 2);
                                    qreal viewCenterX = viewRect.width() / 2;
                                    qreal centerX = pageCenterX - viewCenterX;
                                    if (centerX < 0) centerX = 0;
                                    ui->graphicsView->horizontalScrollBar()->setValue(centerX);
                                }
                            }
                        });

                        ui->statusBar->showMessage(tr("Full page view"), 1500);
                    }

                    m_isZooming = false;
                }
            } else {
                if (m_currentPageItem) {
                    ui->graphicsView->fitInView(m_currentPageItem, Qt::KeepAspectRatio);
                }
            }
        } else if (mode == QPdfView::ZoomMode::FitToWidth) {
            ui->actionFit_to_Width->trigger();
        }
    });

    connect(m_zoomSelector, &ZoomSelector::zoomFactorChanged, this, [this](qreal factor) {
        if (!m_popplerDocument || m_isZooming) {
            return;
        }

        m_isZooming = true;
        if (m_continuousMode) {
            int currentScrollPos = ui->graphicsView->verticalScrollBar()->value();
            qreal scrollRatio = (m_totalPdfHeight > 0) ?
                                    static_cast<qreal>(currentScrollPos) / m_totalPdfHeight : 0;

            QPointF centerPoint = ui->graphicsView->mapToScene(ui->graphicsView->viewport()->rect().center());

            for (int i = 0; i < m_pageCache.size(); ++i) {
                m_pageCache[i] = QImage();
            }
            renderAllPagesForScrolling();
            ui->graphicsView->centerOn(centerPoint);
            ui->graphicsView->horizontalScrollBar()->setValue(0);

            if (m_totalPdfHeight > 0 && ui->graphicsView->verticalScrollBar()) {
                int newScrollPos = static_cast<int>(scrollRatio * m_totalPdfHeight);
                newScrollPos = qBound(0, newScrollPos,
                                      ui->graphicsView->verticalScrollBar()->maximum());
                ui->graphicsView->verticalScrollBar()->setValue(newScrollPos);
            }
            // No need for additional centering - renderAllPagesForScrolling already centers
        } else {
            if (m_currentPage < m_pageCache.size()) {
                m_pageCache[m_currentPage] = QImage();
            }
            renderPage(m_currentPage);
        }

        m_isZooming = false;
    });

    // Set up page selector
    m_pageSelector = new PageSelector(this);
    ui->toolBar->insertWidget(ui->actionNext, m_pageSelector);

    connect(m_pageSelector, &PageSelector::pageChanged, this, [this](int page) {
        if (page >= 0 && page < documentPageCount()) {
            pageSelected(page);
        }
    });
    // /////////////////////////////////////////////////////////////////////////////////////////////////

    // Set up search model
    m_searchModel = m_handleSearch->searchModel();
    m_searchModel->setHorizontalHeaderLabels({tr("Page"), tr("Context")});

    // Set up proxy model
    m_proxyModel->setSourceModel(m_bookmarkModel);
    ui->tocTreeView->setModel(m_proxyModel);
    ui->tocTreeView->setHeaderHidden(true);
    ui->tocTreeView->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->tocTreeView->viewport()->installEventFilter(this);


    // Set the search result delegate
    ui->tocTreeView->setItemDelegate(new SearchResultDelegate(this));
    ui->toolBar->insertWidget(ui->actionSearch, m_searchField);
    m_searchField->setPlaceholderText(tr("Search..."));
    m_searchField->setMaximumWidth(200);
    m_searchField->setClearButtonEnabled(true);

    QAction *tocToggleAction = new QAction(tr("TOC"), this);
    tocToggleAction->setCheckable(true);
    tocToggleAction->setChecked(true);
    tocToggleAction->setIcon(getThemeAwareIcon(":/rec/img/table_view.png"));
    tocToggleAction->setShortcut(QKeySequence(Qt::CTRL | Qt::Key_T));
    tocToggleAction->setToolTip(tr("Toggle Table of Contents (Ctrl+T)"));
    ui->toolBar->addAction(tocToggleAction);
    ui->toolBar->insertAction(ui->actionPrevious, tocToggleAction);
    ui->toolBar->addSeparator();
    connect(tocToggleAction, &QAction::triggered, this, &MainWindow::toggleTocDock);
    connect(ui->tocDock, &QDockWidget::visibilityChanged, this, [tocToggleAction](bool visible) {
        tocToggleAction->setChecked(visible);
    });

    QPalette treePalette = ui->tocTreeView->palette();
    treePalette.setColor(QPalette::Highlight, QColor(0, 120, 215));
    treePalette.setColor(QPalette::HighlightedText, Qt::white);
    ui->tocTreeView->setPalette(treePalette);

    //for dark mode theme icon invert
    ui->actionFit_to_Width->setIcon(getThemeAwareIcon(":/rec/img/fit.png"));
    ui->actionContinuousScroll->setIcon(getThemeAwareIcon(":/rec/img/continuousmode.png"));

    {
        QPalette palette = QApplication::palette();
        QColor bgColor = palette.color(QPalette::Window);
        if (bgColor.lightness() < 128) {
            // Dark mode: use medium-light gray
            ui->graphicsView->setBackgroundBrush(QColor(180, 180, 180));
        } else {
            // Light mode: use dark gray so white
            ui->graphicsView->setBackgroundBrush(QColor(80, 80, 80));
        }
    }

    // /////////////////////////////////////////////////////////////////////////////////////////////////
    // Set up search bar
    m_searchProgressBar = new QProgressBar(this);
    m_searchProgressBar->setRange(0, 100);
    m_searchProgressBar->setTextVisible(true);
    m_searchProgressBar->setFormat("Searching %p%");
    m_searchProgressBar->setFixedWidth(300);
    m_searchProgressBar->setVisible(false);

    m_searchStatusLabel = new QLabel(this);
    m_searchStatusLabel->setVisible(false);

    ui->statusBar->addPermanentWidget(m_searchStatusLabel);
    ui->statusBar->addPermanentWidget(m_searchProgressBar);
    // /////////////////////////////////////////////////////////////////////////////////////////////////

    // Add language selection dropdown
    m_languageComboBox = new QComboBox(this);
    QString configPath = QDir(QCoreApplication::applicationDirPath()).filePath("config.json");
    QFile configFile(configPath);
    if (configFile.open(QIODevice::ReadOnly)) {
        QJsonDocument configDoc = QJsonDocument::fromJson(configFile.readAll());
        if (!configDoc.isNull()) {
            QJsonObject configObj = configDoc.object();
            QJsonArray langSupport = configObj["lang_support"].toArray();
            for (const QJsonValue &langVal : std::as_const(langSupport)) {
                QJsonObject langObj = langVal.toObject();
                QString langCode = langObj["lang"].toString();
                QString displayName = langObj["display"].toString();

                m_languageComboBox->addItem(displayName, langCode);
                m_langMap[m_languageComboBox->count() - 1] = langCode;
            }
        }
    }

    if (m_languageComboBox->count() == 0) {
        m_languageComboBox->addItem("English", "eng");
        m_languageComboBox->addItem("Chinese", "cht");
        m_langMap[0] = "eng";
        m_langMap[1] = "cht";
    }
    ui->toolBar->addWidget(m_languageComboBox);

    connect(m_languageComboBox, QOverload<int>::of(&QComboBox::currentIndexChanged),
            [this](int index) {
                QString newLanguage = m_languageComboBox->itemData(index).toString();
                loadManuals(newLanguage);
                if (m_currentBookId >= 0) {
                    loadManualByBookIdAndLanguage(m_currentBookId, newLanguage);
                }
            });
    // /////////////////////////////////////////////////////////////////////////////////////////////////
    // Set up dropdown menu
    ui->actiondropdown->setMenu(m_manualMenu);
    QList<QToolButton*> buttons = ui->toolBar->findChildren<QToolButton*>();
    for (QToolButton *button : std::as_const(buttons)) {
        if (button->defaultAction() == ui->actiondropdown) {
            button->setPopupMode(QToolButton::InstantPopup);
            button->setText(tr("Manuals"));
            button->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
            break;
        }
    }
}

void MainWindow::setupConnections()
{
    connect(m_popplerRenderer, &PopplerRenderer::pageRendered, this, [this](int page, const QImage &image) {
        if (page == m_currentPage) {
            showPage(image);
        }
        m_pageCache[page] = image;
    });

    // /////////////////////////////////////////////////////////////////////////////////////////////////
    connect(m_handleSearch, &HandleSearch::searchStarted, this, [this]() {
        m_searchProgressBar->setValue(0);
        m_searchProgressBar->setVisible(true);
        m_searchStatusLabel->setVisible(true);

        ui->tocDock->setWindowTitle(tr("Searching..."));
        m_searchModel->clear();
        m_searchModel->setHorizontalHeaderLabels({tr("Page"), tr("Context")});
    });

    connect(m_handleSearch, &HandleSearch::searchProgress, this, [this](int progress) {
        if (progress % 5 == 0 || progress == 100) {
            m_searchProgressBar->setValue(progress);
        }
    });

    connect(m_handleSearch, &HandleSearch::searchCompleted, this, [this](int totalResults) {
        m_handleSearch->removeDuplicateSearchResults();

        int actualResults = m_searchModel->rowCount();

        if (actualResults > 0) {
            if (m_proxyModel->sourceModel() != m_searchModel) {
                m_proxyModel->setSourceModel(m_searchModel);
                ui->tocTreeView->setHeaderHidden(false);
            }

            ui->tocDock->setWindowTitle(tr("Search Results.................(%1) matches").arg(actualResults));

            m_searchProgressBar->setValue(100);
            QTimer::singleShot(3000, this, [this]() {
                m_searchProgressBar->setVisible(false);
            });

            if (m_currentSearchMatches.isEmpty() && !m_searchField->text().isEmpty()) {
                highlightSearchResult(0, m_searchField->text());
            }
        } else {
            if (m_proxyModel->sourceModel() != m_bookmarkModel) {
                m_proxyModel->setSourceModel(m_bookmarkModel);
                ui->tocTreeView->setHeaderHidden(true);
            }
            ui->tocDock->setWindowTitle(tr("Chapter List"));

            if (!m_searchField->text().isEmpty()) {
                ui->tocDock->setWindowTitle(tr("Search Results (0)"));
                QTimer::singleShot(2000, this, [this]() {
                    if (m_proxyModel->sourceModel() != m_searchModel || m_searchField->text().isEmpty()) {
                        ui->tocDock->setWindowTitle(tr("Chapter List"));
                    }
                });
                clearSearchHighlights();
            } else {
                ui->tocDock->setWindowTitle(tr("Chapter List"));
            }
            expandAndHighlightChapter(m_currentPage);
        }

        m_searchProgressBar->setValue(100);
    });

    connect(m_handleSearch, &HandleSearch::searchMatchFound, this, [this](int page) {
        m_navigator->jumpToPage(page);
    });

    connect(m_selectionHandler, &PdfSelectionHandler::linkClicked,
            this, [this](int page) {
                pageSelected(page);
            });

    connect(m_selectionHandler, &PdfSelectionHandler::linkClickedForToc,
            this, [this](int page) {
                expandAndHighlightChapter(page);
            });

    connect(m_selectionHandler, &PdfSelectionHandler::externalLinkClicked,
            this, [this](const QString &url) {
                QMessageBox::StandardButton reply = QMessageBox::question(
                    this,
                    tr("Open External Link"),
                    tr("Open this link in your browser?\n\n%1").arg(url),
                    QMessageBox::Yes | QMessageBox::No
                    );

                if (reply == QMessageBox::Yes) {
                    QDesktopServices::openUrl(QUrl(url));
                }
            });
    // /////////////////////////////////////////////////////////////////////////////////////////////////

    connect(m_searchField, &QLineEdit::textEdited, this, [this]() {
        if (m_handleSearch) {
            m_handleSearch->cancelSearch();
        }

        m_searchModel->clear();
        m_searchModel->setHorizontalHeaderLabels({tr("Page"), tr("Context")});

        m_searchTimer->start();
    });
    connect(m_searchTimer, &QTimer::timeout, this, [this]() {
        QString searchText = m_searchField->text();

        if (searchText.isEmpty()) {
            clearSearchHighlights();

            m_searchStatusLabel->setVisible(false);
            m_searchProgressBar->setVisible(false);

            ui->tocDock->setWindowTitle(tr("Chapter List"));

            if (m_proxyModel->sourceModel() != m_bookmarkModel) {
                m_proxyModel->setSourceModel(m_bookmarkModel);
                ui->tocTreeView->setHeaderHidden(true);
                ui->tocTreeView->expandAll();
            }
            expandAndHighlightChapter(m_currentPage);
        } else {
            m_currentSearchText = searchText;
            m_currentSearchPage = m_currentPage;

            m_currentSearchMatches.clear();
            m_activeSearchMatchIndex = -1;

            if (m_proxyModel->sourceModel() != m_searchModel) {
                m_proxyModel->setSourceModel(m_searchModel);
                ui->tocTreeView->setHeaderHidden(false);
            }

            highlightCurrentPageSearchResults(searchText);
            int lastResultCount = m_searchModel->rowCount();
            if (lastResultCount > 50) {
                if (m_searchTimer->interval() != 1000) {
                    m_searchTimer->setInterval(1000);
                }
            } else {
                if (m_searchTimer->interval() != 800) {
                    m_searchTimer->setInterval(800);
                }
            }
            m_handleSearch->performSearch(searchText);
        }
    });

    connect(m_searchField, &QLineEdit::returnPressed, this, [this]() {
        m_searchTimer->stop();
        QString searchText = m_searchField->text();
        if (!searchText.isEmpty()) {
            highlightCurrentPageSearchResults(searchText);
            m_handleSearch->performSearch(searchText);
        }else {
            m_searchStatusLabel->setVisible(false);
        }
    });
    // /////////////////////////////////////////////////////////////////////////////////////////////////

    connect(m_displayManual, &DisplayManual::navigateToChapter, this, [this](const QString& chapter) {
        m_searchField->setText(chapter);
        m_handleSearch->performSearch(chapter);
    });
    connect(m_displayManual, &DisplayManual::navigateToPage, this, &MainWindow::pageSelected);

    // /////////////////////////////////////////////////////////////////////////////////////////////////
    //zoom-in = zoom-out = fill-width
    connect(ui->actionZoom_In, &QAction::triggered, this, [this]() {
        if (m_isZooming) return;
        m_isZooming = true;

        if (m_zoomSelector->zoomMode() != QPdfView::ZoomMode::Custom) {
            m_zoomSelector->setZoomMode(QPdfView::ZoomMode::Custom);
            m_zoomSelector->setZoomFactor(1.0);
        }

        double newZoom = m_zoomSelector->zoomFactor() * 1.2;
        if (newZoom <= 3.0) {
            QString searchText = m_currentSearchText;

            if (m_continuousMode) {
                int currentScrollPos = ui->graphicsView->verticalScrollBar()->value();
                qreal scrollRatio = (m_totalPdfHeight > 0) ?
                                        static_cast<qreal>(currentScrollPos) / m_totalPdfHeight : 0;

                for (int i = 0; i < m_pageCache.size(); ++i) {
                    m_pageCache[i] = QImage();
                }

                m_zoomSelector->setZoomFactor(newZoom);
                renderAllPagesForScrolling();

                if (m_totalPdfHeight > 0) {
                    int newScrollPos = static_cast<int>(scrollRatio * m_totalPdfHeight);
                    newScrollPos = qBound(0, newScrollPos,
                                          ui->graphicsView->verticalScrollBar()->maximum());
                    ui->graphicsView->verticalScrollBar()->setValue(newScrollPos);
                }
            } else {
                m_zoomSelector->setZoomFactor(newZoom);
                if (m_currentPage < m_pageCache.size()) {
                    m_pageCache[m_currentPage] = QImage();
                }
                renderPage(m_currentPage);
            }
            if (!searchText.isEmpty()) {
                QTimer::singleShot(150, this, [this, searchText]() {
                    m_currentSearchText = searchText;
                    if (m_continuousMode) {
                        highlightSearchResultOnCachedPage(m_currentPage, searchText);
                    } else {
                        highlightCurrentPageSearchResults(searchText);
                    }
                });
            }
        }
        m_isZooming = false;
    });

    connect(ui->actionZoom_Out, &QAction::triggered, this, [this]() {
        if (m_isZooming) return;
        m_isZooming = true;

        if (m_zoomSelector->zoomMode() != QPdfView::ZoomMode::Custom) {
            m_zoomSelector->setZoomMode(QPdfView::ZoomMode::Custom);
            m_zoomSelector->setZoomFactor(1.0);
        }

        double newZoom = m_zoomSelector->zoomFactor() / 1.2;
        if (newZoom >= 0.1) {
            QString searchText = m_currentSearchText;

            if (m_continuousMode) {
                int currentScrollPos = ui->graphicsView->verticalScrollBar()->value();
                qreal scrollRatio = (m_totalPdfHeight > 0) ?
                                        static_cast<qreal>(currentScrollPos) / m_totalPdfHeight : 0;

                for (int i = 0; i < m_pageCache.size(); ++i) {
                    m_pageCache[i] = QImage();
                }

                m_zoomSelector->setZoomFactor(newZoom);
                renderAllPagesForScrolling();

                if (m_totalPdfHeight > 0) {
                    int newScrollPos = static_cast<int>(scrollRatio * m_totalPdfHeight);
                    newScrollPos = qBound(0, newScrollPos,
                                          ui->graphicsView->verticalScrollBar()->maximum());
                    ui->graphicsView->verticalScrollBar()->setValue(newScrollPos);
                }
            } else {
                m_zoomSelector->setZoomFactor(newZoom);
                if (m_currentPage < m_pageCache.size()) {
                    m_pageCache[m_currentPage] = QImage();
                }
                renderPage(m_currentPage);
            }

            if (!searchText.isEmpty()) {
                QTimer::singleShot(150, this, [this, searchText]() {
                    m_currentSearchText = searchText;
                    if (m_continuousMode) {
                        highlightSearchResultOnCachedPage(m_currentPage, searchText);
                    } else {
                        highlightCurrentPageSearchResults(searchText);
                    }
                });
            }
        }
        m_isZooming = false;
    });

    connect(ui->actionFit_to_Width, &QAction::triggered, this, [this]() {
        m_zoomSelector->blockSignals(true);
        m_zoomSelector->setZoomMode(QPdfView::ZoomMode::FitToWidth);
        m_zoomSelector->blockSignals(false);

        if (m_continuousMode) {
            if (m_popplerDocument && m_currentPage >= 0 && m_currentPage < m_popplerDocument->numPages()) {
                if (m_isZooming) return;
                m_isZooming = true;

                QSizeF pageSize = m_popplerRenderer->getPageSize(m_currentPage);
                if (!pageSize.isEmpty() && pageSize.width() > 0) {
                    qreal viewportWidth = ui->graphicsView->viewport()->width();
                    qreal newZoom = (viewportWidth - 25) / pageSize.width();
                    newZoom = qBound(0.1, newZoom, 3.0);

                    int currentScrollPos = ui->graphicsView->verticalScrollBar()->value();
                    qreal scrollRatio = (m_totalPdfHeight > 0) ?
                                            static_cast<qreal>(currentScrollPos) / m_totalPdfHeight : 0;

                    for (int i = 0; i < m_pageCache.size(); ++i) { m_pageCache[i] = QImage(); }

                    m_zoomSelector->blockSignals(true);
                    m_zoomSelector->setZoomFactor(newZoom);
                    m_zoomSelector->blockSignals(false);

                    renderAllPagesForScrolling();

                    QTimer::singleShot(100, this, [this, scrollRatio]() {
                        if (m_continuousMode && m_popplerDocument) {
                            qreal maxPageWidth = m_popplerRenderer->getPageSize(0).width() * m_zoomSelector->zoomFactor();

                            for (int i = 0; i < m_pageItems.size(); ++i) {
                                if (m_pageItems[i]) {
                                    QSizeF size = m_popplerRenderer->getPageSize(i);
                                    qreal pWidth = size.width() * m_zoomSelector->zoomFactor();
                                    qreal xOffset = (maxPageWidth - pWidth) / 2.0;
                                    if (xOffset < 0) xOffset = 0;

                                    QPointF pos = m_pageItems[i]->pos();
                                    m_pageItems[i]->setPos(xOffset, pos.y());
                                }
                            }
                            m_pdfScene->setSceneRect(0, 0, maxPageWidth, m_totalPdfHeight);
                            m_pdfScene->update();
                            ui->graphicsView->horizontalScrollBar()->setValue(0);
                        }

                        if (m_totalPdfHeight > 0 && ui->graphicsView->verticalScrollBar()) {
                            int newScrollPos = static_cast<int>(scrollRatio * m_totalPdfHeight);
                            newScrollPos = qBound(0, newScrollPos, ui->graphicsView->verticalScrollBar()->maximum());
                            ui->graphicsView->verticalScrollBar()->setValue(newScrollPos);
                        }
                    });
                }
                m_isZooming = false;
            }
        }
        else {
            if (m_popplerDocument && m_currentPageItem) {
                QSizeF pageSize = m_popplerRenderer->getPageSize(m_currentPage);
                if (!pageSize.isEmpty() && pageSize.width() > 0) {
                    qreal viewportWidth = ui->graphicsView->viewport()->width();
                    qreal newZoom = (viewportWidth - 25) / pageSize.width();
                    newZoom = qBound(0.1, newZoom, 3.0);

                    m_zoomSelector->blockSignals(true);
                    m_zoomSelector->setZoomFactor(newZoom);
                    m_zoomSelector->blockSignals(false);

                    if (m_currentPage < m_pageCache.size()) { m_pageCache[m_currentPage] = QImage(); }
                    renderPage(m_currentPage);
                    ui->graphicsView->resetTransform();

                    QTimer::singleShot(50, this, [this]() {
                        ui->graphicsView->horizontalScrollBar()->setValue(0);
                    });
                }
            }
        }
    });

    // /////////////////////////////////////////////////////////////////////////////////////////////////
    connect(ui->actionSearch, &QAction::triggered, this, [this]() {
        m_searchField->setFocus();
        m_searchField->selectAll();
    });

    connect(ui->tocTreeView, &QTreeView::doubleClicked, this, [this](const QModelIndex &current) {
        if (m_proxyModel->sourceModel() == m_searchModel && !m_searchField->text().isEmpty()) {
            searchResultSelected(current);
        } else {
            bookmarkSelected(current);
        }
    });

    connect(ui->tocTreeView, &QTreeView::clicked, this, [this](const QModelIndex &current) {
        if (m_proxyModel->sourceModel() == m_searchModel && !m_searchField->text().isEmpty()) {
            searchResultSelected(current);
        } else {
            bookmarkSelected(current);
        }
    });

    connect(m_manualMenu, &QMenu::triggered, this, [this](QAction *action) {
        if (!action) return;

        QString filePath = action->data().toString();
        int bookId = action->property("bookId").toInt();
        QString manualName = action->property("manualName").toString();

        if (!filePath.isEmpty() && QFile::exists(filePath)) {
            m_currentManualName = manualName;
            m_currentBookId = bookId;

            QList<QToolButton*> buttons = ui->toolBar->findChildren<QToolButton*>();
            for (QToolButton *button : std::as_const(buttons)) {
                if (button->defaultAction() == ui->actiondropdown) {
                    button->setText(manualName);
                    break;
                }
            }

            open(QUrl::fromLocalFile(filePath));
        } else if (!filePath.isEmpty()) {
            QMessageBox::warning(this, tr("File Not Found"),
                                 tr("The manual file could not be found:\n%1").arg(filePath));
        }
    });
    connect(m_selectedManual, &SelectedManual::manualSelected, this, &MainWindow::open);
    connect(ui->actionExit, &QAction::triggered, this, &MainWindow::on_actionExit_triggered);
    connect(ui->actionContinuousScroll, &QAction::triggered, this, &MainWindow::toggleContinuousMode);

    // Page navigation with arrow keys
    new QShortcut(Qt::Key_Left, this, [this]() {
        on_actionPrevious_triggered();
    });
    new QShortcut(Qt::Key_Right, this, [this]() {
        on_actionNext_triggered();
    });

    new QShortcut(QKeySequence(Qt::Key_PageUp), this, [this]() {
        onPageUp();
    });
    new QShortcut(QKeySequence(Qt::Key_PageDown), this, [this]() {
        onPageDown();
    });
    // Home key - Jump to first page
    new QShortcut(QKeySequence(Qt::Key_Home), this, [this]() {
        if (m_popplerDocument && m_popplerDocument->numPages() > 0) {
            int firstPage = 0;
            m_currentPage = firstPage;

            if (m_navigator) {
                m_navigator->setCurrentPage(firstPage);
            }
            if (m_pageSelector) {
                m_pageSelector->setCurrentPage(firstPage);
            }
            if (m_selectionHandler) {
                m_selectionHandler->setCurrentPage(firstPage);
            }

            expandAndHighlightChapter(firstPage);

            if (m_continuousMode) {
                adjustContinuousViewForPageChange(firstPage);
            } else {
                renderPage(firstPage);
                scrollToTop();
            }

            statusBar()->showMessage(tr("First page"), 1000);
        }
    });

    // End key - Jump to last page
    new QShortcut(QKeySequence(Qt::Key_End), this, [this]() {
        if (m_popplerDocument && m_popplerDocument->numPages() > 0) {
            int lastPage = m_popplerDocument->numPages() - 1;
            m_currentPage = lastPage;

            if (m_navigator) {
                m_navigator->setCurrentPage(lastPage);
            }
            if (m_pageSelector) {
                m_pageSelector->setCurrentPage(lastPage);
            }
            if (m_selectionHandler) {
                m_selectionHandler->setCurrentPage(lastPage);
            }

            expandAndHighlightChapter(lastPage);

            if (m_continuousMode) {
                adjustContinuousViewForPageChange(lastPage);
            } else {
                renderPage(lastPage);
                scrollToTop();
            }

            statusBar()->showMessage(tr("Last page"), 1000);
        }
    });

}

// Cleanup helper methods
void MainWindow::stopAllTimers()
{
    if (m_backgroundCacheTimer) {
        m_backgroundCacheTimer->stop();
        m_backgroundCacheTimer->disconnect();
        m_backgroundCacheTimer->deleteLater();
        m_backgroundCacheTimer = nullptr;
    }

    if (m_preRenderTimer) {
        m_preRenderTimer->stop();
        m_preRenderTimer->disconnect();
    }

    if (m_searchTimer) {
        m_searchTimer->stop();
        m_searchTimer->disconnect();
    }
}

void MainWindow::disconnectAllSignals()
{
    disconnect();

    if (m_popplerRenderer) {
        m_popplerRenderer->disconnect();
    }
    if (m_handleSearch) {
        m_handleSearch->disconnect();
    }
    if (m_selectionHandler) {
        m_selectionHandler->disconnect();
    }
    if (m_navigator) {
        m_navigator->disconnect();
    }
    if (m_zoomSelector) {
        m_zoomSelector->disconnect();
    }
}

void MainWindow::cleanupGraphicsView()
{
    if (!ui || !ui->graphicsView) return;

    ui->graphicsView->viewport()->removeEventFilter(this);
    if (m_selectionHandler) {
        ui->graphicsView->viewport()->removeEventFilter(m_selectionHandler);
    }

    if (m_selectionHandler) {
        m_selectionHandler->clearSelection();
    }

    if (m_pdfScene) {
        m_pdfScene->blockSignals(true);
        m_pdfScene->clear();
        m_currentPageItem = nullptr;
        m_pageItems.clear();
    }

    ui->graphicsView->setScene(nullptr);
}

void MainWindow::closeEvent(QCloseEvent *event)
{
    saveSettings();
    this->blockSignals(true);

    stopAllTimers();
    disconnectAllSignals();
    cleanupGraphicsView();

    m_pageCache.clear();
    m_highlightedPages.clear();
    m_currentSearchMatches.clear();

    if (m_popplerDocument) {
        delete m_popplerDocument;
        m_popplerDocument = nullptr;
    }
    event->accept();
}

// /////////////////////////////////////////////////////////////////////////////////////////////////
//instance handler
void MainWindow::handleNewConnection()
{
    QLocalSocket *socket = m_localServer->nextPendingConnection();
    if (!socket) return;

    connect(socket, &QLocalSocket::readyRead, this, &MainWindow::readIncomingMessage);
}

void MainWindow::readIncomingMessage()
{
    QLocalSocket *socket = qobject_cast<QLocalSocket*>(sender());
    if (!socket) return;

    if (socket->bytesAvailable() == 0) {
        socket->deleteLater();
        return;
    }

    QByteArray data = socket->readAll();
    QString message = QString::fromUtf8(data);

    QStringList parts = message.split("|");

    if (parts.size() >= 7) {
        QString lang = parts[0];
        int bookId = parts[1].toInt();
        int chapter = parts[2].toInt();
        int index = parts[3].toInt();
        int jumpPage = parts[4].toInt();
        QString key = parts[5];
        QString prefixKeyValue =parts[6];

        this->show();
        this->raise();
        this->activateWindow();

        handleCommandLineArguments(lang, bookId, chapter, index, jumpPage, key, prefixKeyValue);
    }

    socket->disconnectFromServer();
    socket->deleteLater();
}

// ////////////////////////////////////////////////////////////////////////////////////////////////
void MainWindow::loadSettings()
{
    QSettings settings;
    bool continuousMode = settings.value("continuousMode", false).toBool();
    m_continuousMode = continuousMode;
    if (ui->actionContinuousScroll) {
        ui->actionContinuousScroll->setChecked(continuousMode);
    }
    if (settings.contains("geometry")) {
        restoreGeometry(settings.value("geometry").toByteArray());
    } else {
        resize(1181, 655);
    }

    if (settings.contains("windowState")) {
        restoreState(settings.value("windowState").toByteArray());
    }

    bool tocVisible = settings.value("tocDockVisible", true).toBool();
    if (ui->tocDock) {
        ui->tocDock->setVisible(tocVisible);
    }

    QString lastJsonPath = settings.value("lastJsonPath", "").toString();
    if (!lastJsonPath.isEmpty() && QFile::exists(lastJsonPath)) {
        QString exeDir = QCoreApplication::applicationDirPath();
        if (lastJsonPath.contains(exeDir, Qt::CaseInsensitive)) {
            m_customJsonPath = lastJsonPath;
        }
    }
}

void MainWindow::toggleTocDock()
{
    if (ui->tocDock->isVisible()) {
        ui->tocDock->hide();
    } else {
        ui->tocDock->show();
        ui->tocDock->raise();
    }
}

QIcon MainWindow::getThemeAwareIcon(const QString &iconPath)
{
    QPixmap pixmap(iconPath);
    if (pixmap.isNull()) {
        return QIcon();
    }

    QPalette palette = QApplication::palette();
    QColor bgColor = palette.color(QPalette::Window);

    if (bgColor.lightness() < 128) {
        QImage image = pixmap.toImage();
        image.invertPixels();
        return QIcon(QPixmap::fromImage(image));
    }

    return QIcon(pixmap);
}

void MainWindow::saveSettings()
{
    QSettings settings;
    settings.setValue("continuousMode", m_continuousMode);

    settings.setValue("geometry", saveGeometry());
    settings.setValue("windowState", saveState());
    if (ui->tocDock) {
        settings.setValue("tocDockVisible", ui->tocDock->isVisible());
    }
    if (!m_customJsonPath.isEmpty()) {
        settings.setValue("lastJsonPath", m_customJsonPath);
    }
}

int MainWindow::documentPageCount() const
{
    if (m_popplerDocument) {
        return m_popplerDocument->numPages();
    }
    return 0;
}

void MainWindow::renderPage(int pageNumber)
{
    if (!m_popplerDocument || pageNumber < 0 || pageNumber >= m_popplerDocument->numPages())
        return;

    m_currentPage = pageNumber;

    if (m_pageSelector) {
        m_pageSelector->setCurrentPage(pageNumber);
    }

    if (m_selectionHandler) {
        m_selectionHandler->setCurrentPage(pageNumber);
    }

    if (pageNumber != m_currentSearchPage) {
        m_currentSearchMatches.clear();
        m_activeSearchMatchIndex = -1;
    }

    if (pageNumber >= m_pageCache.size()) {
        m_pageCache.resize(m_popplerDocument->numPages());
    }

    qreal renderZoomFactor = 1.0;

    if (m_zoomSelector->zoomMode() == QPdfView::ZoomMode::Custom) {
        renderZoomFactor = m_zoomSelector->zoomFactor();
    } else if (m_zoomSelector->zoomMode() == QPdfView::ZoomMode::FitToWidth) {
        QSizeF pageSize = m_popplerRenderer->getPageSize(pageNumber);
        if (!pageSize.isEmpty() && pageSize.width() > 0) {
            QRectF viewRect = ui->graphicsView->viewport()->rect();
            renderZoomFactor = viewRect.width() / pageSize.width();
            renderZoomFactor *= 0.95;
        }
    }

    qreal dpr = 1.0;
    if (QApplication::primaryScreen()) {
        dpr = QApplication::primaryScreen()->devicePixelRatio();
    }

    QImage pageImage = m_popplerRenderer->renderPageWithHighDpi(pageNumber, renderZoomFactor, dpr);

    if (!m_currentSearchText.isEmpty()) {
        pageImage = applySearchHighlightsToImage(pageNumber, pageImage);
    }

    m_pageCache[pageNumber] = pageImage;

    if (m_continuousMode) {
        if (pageNumber < m_pageItems.size() && m_pageItems[pageNumber]) {
            QPixmap pixmap = QPixmap::fromImage(pageImage);
            if (QApplication::primaryScreen()) {
                pixmap.setDevicePixelRatio(QApplication::primaryScreen()->devicePixelRatio());
            }
            m_pageItems[pageNumber]->setPixmap(pixmap);
        }
    } else {
        showPage(pageImage);
    }
}

void MainWindow::setupHighDpiSupport()
{
    qreal dpr = 1.0;
    if (QApplication::primaryScreen()) {
        dpr = QApplication::primaryScreen()->devicePixelRatio();
    }

    if (m_popplerRenderer) {
        m_popplerRenderer->setDevicePixelRatio(dpr);
    }
    ui->graphicsView->setRenderHints(QPainter::Antialiasing |
                                     QPainter::SmoothPixmapTransform |
                                     QPainter::TextAntialiasing);

    ui->graphicsView->setCacheMode(QGraphicsView::CacheBackground);
    ui->graphicsView->setViewportUpdateMode(QGraphicsView::FullViewportUpdate);
}

void MainWindow::showPage(const QImage &image)
{
    // Only show single page if not in continuous mode
    if (m_continuousMode) {
        return;
    }
    m_pdfScene->clear();

    QImage displayImage = image;
    QImage highlightedImage = displayImage.copy();

    if (m_currentPage == m_currentSearchPage && !m_currentSearchMatches.isEmpty()) {
        QPainter painter(&highlightedImage);
        drawSearchHighlights(&painter, displayImage, m_currentPage);
    }

    QPixmap pixmap = QPixmap::fromImage(displayImage);
    if (QApplication::primaryScreen()) {
        pixmap.setDevicePixelRatio(QApplication::primaryScreen()->devicePixelRatio());
    }

    m_currentPageItem = m_pdfScene->addPixmap(pixmap);

    QRectF itemRect = m_currentPageItem->boundingRect();
    m_pdfScene->setSceneRect(itemRect);

    centerPdfView();
    updateScrollBars();

    ui->graphicsView->setRenderHints(QPainter::Antialiasing |
                                     QPainter::SmoothPixmapTransform |
                                     QPainter::TextAntialiasing);
    ui->graphicsView->viewport()->update();
}

void MainWindow::updateScrollBars()
{
    if (m_continuousMode && !m_pageItems.isEmpty()) {
        // For continuous mode
        QRectF sceneRect = m_pdfScene->sceneRect();
        QRectF viewRect = ui->graphicsView->viewport()->rect();

        ui->graphicsView->horizontalScrollBar()->setRange(0,
                                                          qMax(0, int(sceneRect.width() - viewRect.width())));
        ui->graphicsView->verticalScrollBar()->setRange(0,
                                                        qMax(0, int(sceneRect.height() - viewRect.height())));

        ui->graphicsView->horizontalScrollBar()->setPageStep(viewRect.width());
        ui->graphicsView->verticalScrollBar()->setPageStep(viewRect.height());
    } else if (!m_currentPageItem) {
        return;
    } else {
        // For single page mode (existing code)
        QRectF itemRect = m_currentPageItem->boundingRect();
        QRectF viewRect = ui->graphicsView->viewport()->rect();

        if (m_zoomSelector->zoomMode() == QPdfView::ZoomMode::FitToWidth) {
            ui->graphicsView->horizontalScrollBar()->setRange(0, 0);
            ui->graphicsView->verticalScrollBar()->setRange(0,
                                                            qMax(0, int(itemRect.height() - viewRect.height())));

            ui->graphicsView->verticalScrollBar()->setPageStep(viewRect.height());
        } else {
            QTransform viewTransform = ui->graphicsView->transform();
            ui->graphicsView->horizontalScrollBar()->setRange(0,
                                                              qMax(0, int(itemRect.width() * viewTransform.m11() - viewRect.width())));
            ui->graphicsView->verticalScrollBar()->setRange(0,
                                                            qMax(0, int(itemRect.height() * viewTransform.m22() - viewRect.height())));

            ui->graphicsView->horizontalScrollBar()->setPageStep(viewRect.width());
            ui->graphicsView->verticalScrollBar()->setPageStep(viewRect.height());
        }
    }
}

void MainWindow::centerPdfView()
{
    if (!m_currentPageItem) return;

    if (m_zoomSelector->zoomMode() == QPdfView::ZoomMode::FitToWidth) {
        ui->graphicsView->resetTransform();
        ui->graphicsView->centerOn(m_currentPageItem);
    }
    else {
        ui->graphicsView->resetTransform();
        ui->graphicsView->centerOn(m_currentPageItem);
    }

    updateScrollBars();
}

void MainWindow::resizeEvent(QResizeEvent *event)
{
    QMainWindow::resizeEvent(event);

    if (m_continuousMode && m_popplerDocument && !m_pageItems.isEmpty()) {
        ui->graphicsView->horizontalScrollBar()->setValue(0);

        QTimer::singleShot(10, this, [this]() {
            if (m_continuousMode && m_popplerDocument && !m_pageItems.isEmpty()) {
                int currentScrollPos = ui->graphicsView->verticalScrollBar()->value();
                qreal scrollRatio = (m_totalPdfHeight > 0) ?
                                        static_cast<qreal>(currentScrollPos) / m_totalPdfHeight : 0;

                qreal viewportWidth = ui->graphicsView->viewport()->width();
                qreal zoomFactor = m_zoomSelector->zoomFactor();

                qreal maxPageWidth = 0;
                for (int i = 0; i < m_popplerDocument->numPages(); ++i) {
                    QSizeF pageSize = m_popplerRenderer->getPageSize(i);
                    maxPageWidth = qMax(maxPageWidth, pageSize.width() * zoomFactor);
                }
                qreal sceneWidth = qMax(maxPageWidth, viewportWidth);
                m_pdfScene->setSceneRect(0, 0, sceneWidth, m_totalPdfHeight);

                for (int i = 0; i < m_pageItems.size(); ++i) {
                    if (m_pageItems[i]) {
                        QSizeF pageSize = m_popplerRenderer->getPageSize(i);
                        qreal pageWidth = pageSize.width() * zoomFactor;
                        qreal centerX = (viewportWidth - pageWidth) / 2.0;
                        if (centerX < 0) centerX = 0;

                        QPointF pos = m_pageItems[i]->pos();
                        m_pageItems[i]->setPos(centerX, pos.y());
                    }
                }

                m_pdfScene->update();
                ui->graphicsView->horizontalScrollBar()->setValue(0);

                if (m_totalPdfHeight > 0 && ui->graphicsView->verticalScrollBar()) {
                    int newScrollPos = static_cast<int>(scrollRatio * m_totalPdfHeight);
                    newScrollPos = qBound(0, newScrollPos,
                                          ui->graphicsView->verticalScrollBar()->maximum());
                    ui->graphicsView->verticalScrollBar()->setValue(newScrollPos);
                }
            }
        });

        QTimer::singleShot(200, this, [this]() {
            if (m_continuousMode && m_popplerDocument && !m_pageItems.isEmpty()) {
                qreal viewportWidth = ui->graphicsView->viewport()->width();
                qreal zoomFactor = m_zoomSelector->zoomFactor();

                for (int i = 0; i < m_pageItems.size(); ++i) {
                    if (m_pageItems[i]) {
                        QSizeF pageSize = m_popplerRenderer->getPageSize(i);
                        qreal pageWidth = pageSize.width() * zoomFactor;
                        qreal centerX = (viewportWidth - pageWidth) / 2.0;
                        if (centerX < 0) centerX = 0;

                        QPointF pos = m_pageItems[i]->pos();
                        m_pageItems[i]->setPos(centerX, pos.y());
                    }
                }
                m_pdfScene->update();
                ui->graphicsView->horizontalScrollBar()->setValue(0);
                ui->graphicsView->viewport()->update();
            }
        });
    }
    else {
        if (m_zoomSelector->zoomMode() == QPdfView::ZoomMode::FitToWidth) {
            if (m_currentPage >= 0) {
                if (m_currentPage < m_pageCache.size()) {
                    m_pageCache[m_currentPage] = QImage();
                }
                renderPage(m_currentPage);
            }
        }
        updateScrollBars();
    }
}

void MainWindow::pageSelected(int page) {
    m_currentPage = page;
    if (m_selectionHandler) {
        m_selectionHandler->setCurrentPage(page);
    }
    if (m_navigator) {
        m_navigator->setCurrentPage(page);
    }

    if (m_pageSelector) {
        m_pageSelector->setCurrentPage(page);
    }

    if (m_proxyModel->sourceModel() != m_searchModel || m_searchField->text().isEmpty()) {
        expandAndHighlightChapter(page);
    }

    if (m_continuousMode) {
        // In continuous mode, scroll to the selected page
        adjustContinuousViewForPageChange(page);
    } else {
        // In single page mode, render the selected page
        renderPage(page);
        scrollToTop();
    }
}

void MainWindow::bookmarkSelected(const QModelIndex &index)
{
    if (!index.isValid()) return;

    int page = index.data(Qt::UserRole).toInt();
    if (page > 0) {
        int targetPage = page - 1;

        m_currentPage = targetPage;
        if (m_navigator) {
            m_navigator->setCurrentPage(targetPage);
        }
        if (m_selectionHandler) {
            m_selectionHandler->setCurrentPage(targetPage);
        }

        QString chapterTitle = index.data(Qt::DisplayRole).toString();
        setWindowTitle(tr("ManualViewer_V%1 - %2 - %3")
                           .arg(QCoreApplication::applicationVersion(), m_currentManualName, chapterTitle));

        m_isManualNavigation = true;
        highlightBookmarkDirectly(index);

        if (m_continuousMode) {
            // In continuous mode, just scroll to the page
            adjustContinuousViewForPageChange(targetPage);
        } else {
            // In single page mode, render the page
            renderPage(targetPage);
            scrollToTop();
        }

        QTimer::singleShot(100, this, [this]() {
            m_isManualNavigation = false;
        });
    }
}

void MainWindow::searchResultSelected(const QModelIndex &current)
{
    if (!current.isValid()) return;

    QModelIndex pageIndex;
    if (current.column() == 1) {
        pageIndex = current.sibling(current.row(), 0);
    } else {
        pageIndex = current;
    }

    int page = pageIndex.data(Qt::UserRole).toInt();
    int matchIndex = pageIndex.data(Qt::UserRole + 1).toInt();

    if (page >= 0 && matchIndex >= 0) {
        m_currentPage = page;

        if (m_pageSelector) {
            m_pageSelector->setCurrentPage(page);
        }

        if (m_navigator) {
            m_navigator->setCurrentPage(page);
        }

        m_activeSearchMatchIndex = matchIndex;
        if (m_proxyModel->sourceModel() != m_searchModel) {
            m_proxyModel->setSourceModel(m_searchModel);
            ui->tocTreeView->setHeaderHidden(false);
        }

        if (m_continuousMode) {
            adjustContinuousViewForPageChange(page);
            highlightSearchResultOnCachedPage(page, m_searchField->text());
            if (current.isValid()) {
                ui->tocTreeView->selectionModel()->clear();
                ui->tocTreeView->setCurrentIndex(current);
                ui->tocTreeView->selectionModel()->select(
                    current,
                    QItemSelectionModel::ClearAndSelect | QItemSelectionModel::Rows
                    );
                ui->tocTreeView->scrollTo(current, QAbstractItemView::PositionAtCenter);
            }
        } else {
            highlightSearchResult(page, m_searchField->text());
            renderPage(page);
            scrollToTop();
            if (current.isValid()) {
                ui->tocTreeView->selectionModel()->clear();
                ui->tocTreeView->setCurrentIndex(current);
                ui->tocTreeView->selectionModel()->select(
                    current,
                    QItemSelectionModel::ClearAndSelect | QItemSelectionModel::Rows
                    );
                ui->tocTreeView->scrollTo(current, QAbstractItemView::PositionAtCenter);
            }
        }

        QString context = current.sibling(current.row(), 1).data(Qt::DisplayRole).toString();
        context.remove(QRegularExpression("<[^>]*>"));
        setWindowTitle(tr("ManualViewer_V%1 - %2 - Search: %3")
                           .arg(QCoreApplication::applicationVersion(), m_currentManualName, context));
    }
}

void MainWindow::generateManualsJson()
{
    if(m_jsonGenerate){
        m_jsonGenerate->Call_generateManualsJson();
    }
}

void MainWindow::updateLanguageComboBox(const QString &language)
{
    if (!m_languageComboBox) {
        return;
    }

    for (int i = 0; i < m_languageComboBox->count(); ++i) {
        QString langCode = m_languageComboBox->itemData(i).toString();
        if (langCode == language) {
            m_languageComboBox->blockSignals(true);
            m_languageComboBox->setCurrentIndex(i);
            m_languageComboBox->blockSignals(false);
        }
    }
}

void MainWindow::open(const QUrl &docLocation)
{
    if (docLocation.isLocalFile()) {
        QString filePath = docLocation.toLocalFile();

        if (m_selectionHandler) {
            m_selectionHandler->clearSelection();
        }
        if (m_searchField) {
            m_searchField->clear();
        }
        clearSearchHighlights();
        ui->tocDock->setWindowTitle(tr("Chapter List"));

        if (m_proxyModel && m_bookmarkModel) {
            m_proxyModel->setSourceModel(m_bookmarkModel);
            ui->tocTreeView->setHeaderHidden(true);
        }

        if (m_searchModel) {
            m_searchModel->clear();
            m_searchModel->setHorizontalHeaderLabels({tr("Page"), tr("Context")});
        }

        // Stop all timers before loading new document
        if (m_backgroundCacheTimer) {
            m_backgroundCacheTimer->stop();
        }
        if (m_preRenderTimer) {
            m_preRenderTimer->stop();
        }
        if (m_searchTimer) {
            m_searchTimer->stop();
        }

        if (m_popplerDocument) {
            delete m_popplerDocument;
            m_popplerDocument = nullptr;
        }

        m_pdfScene->clear();
        m_currentPageItem = nullptr;
        clearPageItems();
        m_pageCache.clear();
        m_highlightedPages.clear();
        m_currentPage = 0;
        m_currentSearchText.clear();
        m_currentSearchMatches.clear();

        if (ui->graphicsView->horizontalScrollBar()) {
            ui->graphicsView->horizontalScrollBar()->setValue(0);
        }

        m_currentBookId = extractBookIdFromPath(filePath);

        std::unique_ptr<Poppler::Document> tempDoc(Poppler::Document::load(filePath));
        m_popplerDocument = tempDoc.release();
        if (!m_popplerDocument || m_popplerDocument->isLocked()) {
            QMessageBox::warning(this, tr("Error"), tr("Could not load PDF"));
            return;
        }

        if (m_popplerDocument) {
            m_pageSelector->setPageCount(m_popplerDocument->numPages());
            m_pageSelector->setCurrentPage(0);
        }

        m_selectionHandler->setDocument(m_popplerDocument);
        m_pageCache.resize(m_popplerDocument->numPages());

        m_popplerDocument->setRenderHint(Poppler::Document::Antialiasing, true);
        m_popplerDocument->setRenderHint(Poppler::Document::TextAntialiasing, true);
        m_popplerDocument->setRenderHint(Poppler::Document::TextHinting, true);
        m_popplerDocument->setRenderHint(Poppler::Document::TextSlightHinting, true);
        m_popplerDocument->setRenderHint(Poppler::Document::ThinLineSolid, true);


        m_handleSearch->setCurrentManualPath(filePath);
        m_selectionHandler->setCurrentManualPath(filePath);
        m_popplerRenderer->loadDocument(filePath);

        loadBookmarks();
        QTimer::singleShot(10, this, [this]() {
            expandAndHighlightChapter(m_currentPage);
        });

        QFileInfo fileInfo(filePath);
        m_currentManualName = fileInfo.baseName();
        setWindowTitle(tr("ManualViewer_V%1 - %2")
                           .arg(QCoreApplication::applicationVersion(), m_currentManualName));

        QList<QToolButton*> buttons = ui->toolBar->findChildren<QToolButton*>();
        for (QToolButton *button : std::as_const(buttons)) {
            if (button->defaultAction() == ui->actiondropdown) {
                button->setText(m_currentManualName);
                break;
            }
        }
        if (m_continuousMode) {
            ui->actionContinuousScroll->setChecked(true);
            QTimer::singleShot(100, this, [this]() {
                setupContinuousModeAfterLoad();
            });
        } else {
            renderPage(0);
        }
    }
}

int MainWindow::extractBookIdFromPath(const QString &filePath)
{
    QString exeDir = QCoreApplication::applicationDirPath();
    QString jsonPath = m_customJsonPath.isEmpty()
                           ? QDir(exeDir).filePath("manuals.json")
                           : m_customJsonPath;

    if (!QFile::exists(jsonPath)) {
        QString altJsonPath = QDir(exeDir).filePath("FV_Manuals.json");
        if (QFile::exists(altJsonPath)) {
            jsonPath = altJsonPath;
        } else {
            return -1;
        }
    }

    QFile file(jsonPath);
    if (!file.open(QIODevice::ReadOnly)) {
        return -1;
    }

    QJsonDocument doc = QJsonDocument::fromJson(file.readAll());
    QJsonObject rootObj = doc.object();
    QJsonArray manuals = rootObj["manual_list"].toArray();

    QString baseName = QFileInfo(filePath).baseName();

    for (const QJsonValue &value : std::as_const(manuals)) {
        QJsonObject manual = value.toObject();
        QString manualPath = QDir(QCoreApplication::applicationDirPath())
                                 .absoluteFilePath(manual["path"].toString());

        if (QFileInfo(manualPath).baseName() == baseName) {
            return manual["bookid"].toInt();
        }
    }

    return -1;
}

void MainWindow::loadManualByBookIdAndLanguage(int bookId, const QString &language)
{
    if (bookId < 0) return;

    QString jsonPath = m_customJsonPath.isEmpty()
                           ? QCoreApplication::applicationDirPath() + "/manuals.json"
                           : m_customJsonPath;

    QFile file(jsonPath);
    if (!file.open(QIODevice::ReadOnly)) {
        qWarning() << "Failed to open manuals.json";
        return;
    }

    QJsonDocument doc = QJsonDocument::fromJson(file.readAll());
    QJsonObject rootObj = doc.object();
    QJsonArray manuals = rootObj["manual_list"].toArray();

    for (const QJsonValue &value : std::as_const(manuals)) {
        QJsonObject manual = value.toObject();

        if (manual["bookid"].toInt() == bookId &&
            manual["language"].toString() == language) {

            QString fullPath = QDir(QCoreApplication::applicationDirPath())
            .absoluteFilePath(manual["path"].toString());

            m_lastPageBeforeLanguageSwitch = m_currentPage;

            if (QFile::exists(fullPath)) {
                open(QUrl::fromLocalFile(fullPath));
                if (m_lastPageBeforeLanguageSwitch >= 0 &&
                    m_lastPageBeforeLanguageSwitch < documentPageCount()) {
                    QTimer::singleShot(500, this, [this]() {
                        pageSelected(m_lastPageBeforeLanguageSwitch);
                    });
                }
                return;
            } else {
                qWarning() << "Manual file not found:" << fullPath;
                statusBar()->showMessage(
                    tr("Manual not available in %1").arg(language), 3000);
                return;
            }
        }
    }
    statusBar()->showMessage(
        tr("This manual is not available in %1").arg(language), 3000);
}

void MainWindow::setupContinuousModeAfterLoad()
{
    if (!m_popplerDocument) return;

    int targetPage = m_currentPage;
    m_continuousSwitchCenterPage = targetPage;
    m_isSwitchingToContinuous = true;

    if (m_currentPageItem) {
        m_pdfScene->removeItem(m_currentPageItem);
        delete m_currentPageItem;
        m_currentPageItem = nullptr;
    }

    if (m_zoomSelector->zoomMode() == QPdfView::ZoomMode::FitToWidth) {
        m_zoomSelector->setZoomMode(QPdfView::ZoomMode::Custom);
    }

    m_pdfScene->clear();
    clearPageItems();
    m_totalPdfHeight = 0;

    m_pageCache.clear();
    m_pageCache.resize(m_popplerDocument->numPages());

    int totalPages = m_popplerDocument->numPages();

    for (int i = 0; i < totalPages; ++i) {
        QGraphicsPixmapItem *placeholder = new QGraphicsPixmapItem();
        placeholder->setPos(0, 0);
        placeholder->setVisible(false);
        m_pdfScene->addItem(placeholder);
        m_pageItems.append(placeholder);
    }

    qreal zoomFactor = m_zoomSelector->zoomFactor();
    QSizeF pageSize = m_popplerRenderer->getPageSize(0);
    if (!pageSize.isEmpty()) {
        qreal pageHeight = pageSize.height() * zoomFactor;
        m_totalPdfHeight = totalPages * (pageHeight + 10);
        m_pdfScene->setSceneRect(0, 0, pageSize.width() * zoomFactor, m_totalPdfHeight);
    }

    setupContinuousViewInitialPages(targetPage);
    adjustContinuousViewForPageChange(targetPage);

    QTimer::singleShot(80, this, [this, targetPage]() {
        if (m_continuousMode && m_popplerDocument && !m_pageItems.isEmpty()) {

            qreal viewportWidth = ui->graphicsView->viewport()->width();
            qreal zoomFactor = m_zoomSelector->zoomFactor();

            qreal maxPageWidth = 0;
            for (int i = 0; i < m_popplerDocument->numPages(); ++i) {
                QSizeF ps = m_popplerRenderer->getPageSize(i);
                maxPageWidth = qMax(maxPageWidth, ps.width() * zoomFactor);
            }

            qreal sceneWidth = qMax(maxPageWidth, viewportWidth);
            m_pdfScene->setSceneRect(0, 0, sceneWidth, m_totalPdfHeight);

            for (int i = 0; i < m_pageItems.size(); ++i) {
                if (m_pageItems[i]) {
                    QSizeF ps = m_popplerRenderer->getPageSize(i);
                    qreal pageWidth = ps.width() * zoomFactor;
                    qreal centerX = (sceneWidth - pageWidth) / 2.0;
                    if (centerX < 0) centerX = 0;

                    QPointF pos = m_pageItems[i]->pos();
                    m_pageItems[i]->setPos(centerX, pos.y());
                }
            }
            m_pdfScene->update();
            ui->graphicsView->horizontalScrollBar()->setValue(0);
        }

        preCachePagesForContinuousMode(targetPage);
        m_isSwitchingToContinuous = false;
    });
}

// ==========================highlighting text ======================================

void MainWindow::highlightSearchResult(int page, const QString &searchText)
{
    if (!m_popplerDocument || page < 0 || page >= m_popplerDocument->numPages())
        return;

    m_currentSearchText = searchText;
    m_currentSearchPage = page;

    m_currentSearchMatches.clear();

    std::unique_ptr<Poppler::Page> pageObj(m_popplerDocument->page(page));
    if (pageObj) {
        m_currentSearchMatches = pageObj->search(searchText, Poppler::Page::IgnoreCase);

        if (m_activeSearchMatchIndex >= m_currentSearchMatches.size()) {
            m_activeSearchMatchIndex = m_currentSearchMatches.isEmpty() ? -1 : 0;
        }
    }
    renderPage(page);
}

void MainWindow::highlightCurrentPageSearchResults(const QString &searchText)
{
    if (!m_popplerDocument || searchText.isEmpty() || m_currentPage < 0)
        return;

    std::unique_ptr<Poppler::Page> pageObj(m_popplerDocument->page(m_currentPage));
    if (pageObj) {
        m_currentSearchMatches = pageObj->search(searchText, Poppler::Page::IgnoreCase);
        if (!m_currentSearchMatches.isEmpty()) {
            renderPage(m_currentPage);
        } else {
            clearSearchHighlights();
        }
    }
}

void MainWindow::highlightSearchResultOnCachedPage(int page, const QString &searchText)
{
    if (!m_popplerDocument || page < 0 || page >= m_popplerDocument->numPages())
        return;

    std::unique_ptr<Poppler::Page> pageObj(m_popplerDocument->page(page));
    if (!pageObj) return;

    QList<QRectF> searchMatches = pageObj->search(searchText, Poppler::Page::IgnoreCase);

    if (!searchMatches.isEmpty()) {
        QImage baseImage;
        if (page < m_pageCache.size() && !m_pageCache[page].isNull()) {
            baseImage = m_pageCache[page];
        } else {
            baseImage = m_popplerRenderer->renderPage(page, m_zoomSelector->zoomFactor());
            if (page >= m_pageCache.size()) {
                m_pageCache.resize(m_popplerDocument->numPages());
            }
            m_pageCache[page] = baseImage;
        }

        if (baseImage.isNull()) return;

        QImage highlightedImage = baseImage.copy();
        QPainter painter(&highlightedImage);

        QSizeF pageSize = m_popplerRenderer->getPageSize(page);
        if (!pageSize.isEmpty()) {
            qreal scaleX = highlightedImage.width() / pageSize.width();
            qreal scaleY = highlightedImage.height() / pageSize.height();

            for (int i = 0; i < searchMatches.size(); ++i) {
                const QRectF &matchRect = searchMatches[i];
                QRectF scaledRect(
                    matchRect.x() * scaleX,
                    matchRect.y() * scaleY,
                    matchRect.width() * scaleX,
                    matchRect.height() * scaleY
                    );

                scaledRect.adjust(-2, -2, 2, 2);

                if (i == m_activeSearchMatchIndex) {
                    QColor activeHighlightColor(255, 255, 0, 80);
                    QPen activeBorderPen(Qt::red, 2.5);
                    painter.setPen(activeBorderPen);
                    painter.setBrush(activeHighlightColor);
                } else {
                    QColor highlightColor(255, 255, 0, 50);
                    QPen borderPen(Qt::cyan, 2);
                    painter.setPen(borderPen);
                    painter.setBrush(highlightColor);
                }

                painter.drawRect(scaledRect);
                painter.fillRect(scaledRect, painter.brush().color());
            }
        }

        painter.end();

        m_highlightedPages[page] = highlightedImage;
        if (m_continuousMode && page < m_pageItems.size() && m_pageItems[page]) {
            QPixmap pixmap = QPixmap::fromImage(highlightedImage);
            if (QApplication::primaryScreen()) {
                pixmap.setDevicePixelRatio(QApplication::primaryScreen()->devicePixelRatio());
            }
            m_pageItems[page]->setPixmap(pixmap);
        }
    } else {
        m_highlightedPages.remove(page);

        if (page < m_pageCache.size() && !m_pageCache[page].isNull() &&
            m_continuousMode && page < m_pageItems.size() && m_pageItems[page]) {
            QPixmap pixmap = QPixmap::fromImage(m_pageCache[page]);
            if (QApplication::primaryScreen()) {
                pixmap.setDevicePixelRatio(QApplication::primaryScreen()->devicePixelRatio());
            }
            m_pageItems[page]->setPixmap(pixmap);
        }
    }
}

void MainWindow::drawSearchHighlights(QPainter *painter, const QImage &image, int page)
{
    if (m_currentSearchMatches.isEmpty() || page != m_currentSearchPage || page != m_currentPage)
        return;

    painter->save();

    QSizeF pageSize = m_popplerRenderer->getPageSize(page);
    if (pageSize.isEmpty()) {
        painter->restore();
        return;
    }

    qreal scaleX = image.width() / pageSize.width();
    qreal scaleY = image.height() / pageSize.height();

    if (m_activeSearchMatchIndex >= m_currentSearchMatches.size()) {
        m_activeSearchMatchIndex = -1;
    }

    for (int i = 0; i < m_currentSearchMatches.size(); ++i) {
        const QRectF &matchRect = m_currentSearchMatches[i];

        QRectF scaledRect(
            matchRect.x() * scaleX,
            matchRect.y() * scaleY,
            matchRect.width() * scaleX,
            matchRect.height() * scaleY
            );

        scaledRect.adjust(-2, -2, 2, 2);

        if (i == m_activeSearchMatchIndex) {
            QColor activeHighlightColor(255, 255, 0, 80);
            QPen activeBorderPen(Qt::red, 2.5);

            painter->setPen(activeBorderPen);
            painter->setBrush(activeHighlightColor);

            painter->drawRect(scaledRect);
            painter->fillRect(scaledRect, activeHighlightColor);

        } else {
            QColor highlightColor(255, 255, 0, 50);
            QPen borderPen(Qt::cyan, 2);

            painter->setPen(borderPen);
            painter->setBrush(highlightColor);

            painter->drawRect(scaledRect);
            painter->fillRect(scaledRect, highlightColor);
        }
    }

    painter->restore();
}

QImage MainWindow::applySearchHighlightsToImage(int page, const QImage &baseImage)
{
    if (!m_popplerDocument || page < 0 || page >= m_popplerDocument->numPages() ||
        m_currentSearchText.isEmpty() || baseImage.isNull()) {
        return baseImage;
    }

    std::unique_ptr<Poppler::Page> pageObj(m_popplerDocument->page(page));
    if (!pageObj) return baseImage;

    QList<QRectF> searchMatches = pageObj->search(m_currentSearchText, Poppler::Page::IgnoreCase);
    if (searchMatches.isEmpty()) return baseImage;

    QImage highlightedImage = baseImage.copy();
    QPainter painter(&highlightedImage);

    QSizeF pageSize = m_popplerRenderer->getPageSize(page);
    if (!pageSize.isEmpty()) {
        qreal scaleX = highlightedImage.width() / pageSize.width();
        qreal scaleY = highlightedImage.height() / pageSize.height();

        for (int i = 0; i < searchMatches.size(); ++i) {
            const QRectF &matchRect = searchMatches[i];
            QRectF scaledRect(
                matchRect.x() * scaleX,
                matchRect.y() * scaleY,
                matchRect.width() * scaleX,
                matchRect.height() * scaleY
                );

            scaledRect.adjust(-2, -2, 2, 2);

            bool isActiveMatch = (page == m_currentSearchPage && i == m_activeSearchMatchIndex);

            if (isActiveMatch) {
                QColor activeHighlightColor(255, 255, 0, 80);
                QPen activeBorderPen(Qt::red, 3);
                painter.setPen(activeBorderPen);
                painter.setBrush(activeHighlightColor);
            } else {
                QColor highlightColor(255, 255, 0, 50);
                QPen borderPen(Qt::cyan, 2);
                painter.setPen(borderPen);
                painter.setBrush(highlightColor);
            }

            painter.drawRect(scaledRect);
            painter.fillRect(scaledRect, painter.brush().color());
        }
    }

    painter.end();
    return highlightedImage;
}

void MainWindow::clearSearchHighlights()
{
    m_currentSearchMatches.clear();
    m_currentSearchText.clear();
    m_currentSearchPage = -1;
    m_activeSearchMatchIndex = -1;
    m_highlightedPages.clear();

    if (m_currentPage >= 0) {
        renderPage(m_currentPage);
    }
}

QRectF MainWindow::documentToViewport(const QRectF &documentRect, const QImage &image) const
{
    if (!m_popplerDocument) return QRectF();

    QSizeF pageSize = m_popplerRenderer->getPageSize(m_currentSearchPage);
    if (pageSize.isEmpty()) return QRectF();

    qreal scaleX = image.width() / pageSize.width();
    qreal scaleY = image.height() / pageSize.height();

    return QRectF(
        documentRect.x() * scaleX,
        documentRect.y() * scaleY,
        documentRect.width() * scaleX,
        documentRect.height() * scaleY
        );
}
//===========================================================================================
//===============================ContinuousScroll============================================
void MainWindow::toggleContinuousMode()
{
    m_continuousMode = ui->actionContinuousScroll->isChecked();

    saveSettings();

    if (m_selectionHandler) {
        m_selectionHandler->clearSelection();
    }

    QString currentSearchText = m_searchField->text();
    bool wasInSearchMode = (m_proxyModel->sourceModel() == m_searchModel);

    if (m_continuousMode) {
        for (int i = 0; i < m_pageCache.size(); ++i) {
            m_pageCache[i] = QImage();
        }
        if (m_popplerDocument) {
            setupContinuousModeAfterLoad();

            if (!currentSearchText.isEmpty()) {
                QTimer::singleShot(200, this, [this, currentSearchText, wasInSearchMode]() {
                    m_currentSearchText = currentSearchText;
                    m_currentSearchPage = m_currentPage;
                    m_activeSearchMatchIndex = 0;

                    if (wasInSearchMode && m_proxyModel->sourceModel() != m_searchModel) {
                        m_proxyModel->setSourceModel(m_searchModel);
                        ui->tocTreeView->setHeaderHidden(false);
                    }

                    if (m_currentPage >= 0 && m_currentPage < m_pageItems.size()) {
                        highlightSearchResultOnCachedPage(m_currentPage, currentSearchText);
                    }
                });
            }
        }
    } else {
        if (!m_pageItems.isEmpty()) {
            int scrollPos = ui->graphicsView->verticalScrollBar()->value();
            int viewportHeight = ui->graphicsView->viewport()->height();
            int viewportCenter = scrollPos + viewportHeight / 2;

            int newCurrentPage = 0;
            qreal minDistanceToCenter = std::numeric_limits<qreal>::max();

            for (int i = 0; i < m_pageItems.size(); ++i) {
                QGraphicsPixmapItem *pageItem = m_pageItems[i];
                if (pageItem && pageItem->isVisible()) {
                    qreal pageTop = pageItem->pos().y();
                    qreal pageHeight = pageItem->boundingRect().height();
                    qreal pageCenter = pageTop + pageHeight / 2;

                    qreal distanceToCenter = std::abs(pageCenter - viewportCenter);

                    if (distanceToCenter < minDistanceToCenter) {
                        minDistanceToCenter = distanceToCenter;
                        newCurrentPage = i;
                    }
                }
            }

            m_currentPage = newCurrentPage;

            if (m_pageSelector) {
                m_pageSelector->setCurrentPage(m_currentPage);
            }
            if (m_navigator) {
                m_navigator->setCurrentPage(m_currentPage);
            }
            if (m_selectionHandler) {
                m_selectionHandler->setCurrentPage(m_currentPage);
            }
        }
        for (int i = 0; i < m_pageCache.size(); ++i) {
            m_pageCache[i] = QImage();
        }
        clearPageItems();

        if (!currentSearchText.isEmpty() && wasInSearchMode) {
            QTimer::singleShot(150, this, [this, currentSearchText]() {
                m_currentSearchText = currentSearchText;
                highlightCurrentPageSearchResults(currentSearchText);
            });
        }

        if (m_currentPage >= 0) {
            renderPage(m_currentPage);
            if (!currentSearchText.isEmpty()) {
                QTimer::singleShot(100, this, [this, currentSearchText]() {
                    m_currentSearchText = currentSearchText;
                    highlightCurrentPageSearchResults(currentSearchText);
                });
            }
        }
        scrollToTop();
    }
}

void MainWindow::setupContinuousViewInitialPages(int centerPage)
{
    if (!m_popplerDocument) return;

    int totalPages = m_popplerDocument->numPages();
    qreal zoomFactor = m_zoomSelector->zoomFactor();
    qreal currentY = 0;

    for (int i = 0; i < totalPages; ++i) {
        QSizeF pageSize = m_popplerRenderer->getPageSize(i);
        if (!pageSize.isEmpty()) {
            qreal pageHeight = pageSize.height() * zoomFactor;

            if (i < m_pageItems.size()) {
                m_pageItems[i]->setPos(0, currentY);
                m_pageItems[i]->setVisible(false);
            }

            currentY += pageHeight + 10;
        }
    }

    m_totalPdfHeight = currentY;
    m_pdfScene->setSceneRect(0, 0,
                             m_popplerRenderer->getPageSize(0).width() * zoomFactor,
                             m_totalPdfHeight);

    int startPage = qMax(0, centerPage - 3);
    int endPage = qMin(totalPages - 1, centerPage + 3);

    for (int page = startPage; page <= endPage; ++page) {
        if (page < m_pageItems.size() && m_pageItems[page]) {
            QImage pageImage;

            if (page < m_pageCache.size() && !m_pageCache[page].isNull()) {
                pageImage = m_pageCache[page];
            } else {
                pageImage = m_popplerRenderer->renderPage(page, zoomFactor);
                if (!pageImage.isNull()) {
                    if (page >= m_pageCache.size()) {
                        m_pageCache.resize(totalPages);
                    }
                    m_pageCache[page] = pageImage;
                }
            }

            if (!pageImage.isNull()) {
                QPixmap pixmap = QPixmap::fromImage(pageImage);
                if (QApplication::primaryScreen()) {
                    pixmap.setDevicePixelRatio(QApplication::primaryScreen()->devicePixelRatio());
                }
                m_pageItems[page]->setPixmap(pixmap);
                m_pageItems[page]->setVisible(true);
            }
        }

        if (page % 2 == 0) {
            QCoreApplication::processEvents();
        }
    }

    updateScrollBars();
}

void MainWindow::preCachePagesForContinuousMode(int centerPage)
{
    if (!m_popplerDocument || !m_continuousMode) return;

    if (m_backgroundCacheTimer) {
        m_backgroundCacheTimer->stop();
        delete m_backgroundCacheTimer;
        m_backgroundCacheTimer = nullptr;
    }

    m_backgroundCacheTimer = new QTimer(this);
    m_backgroundCacheTimer->setInterval(100);
    m_backgroundCacheTimer->setSingleShot(false);

    int totalPages = m_popplerDocument->numPages();
    int currentCacheIndex = 0;
    QSet<int> pagesToCache;

    QRectF viewportRect = ui->graphicsView->mapToScene(
                                              ui->graphicsView->viewport()->rect()).boundingRect();

    int firstVisiblePage = -1;
    int lastVisiblePage = -1;

    for (int i = 0; i < totalPages && i < m_pageItems.size(); ++i) {
        if (m_pageItems[i]) {
            QPointF pagePos = m_pageItems[i]->pos();
            QSizeF pageSize = m_popplerRenderer->getPageSize(i);
            qreal zoomFactor = m_zoomSelector->zoomFactor();
            QRectF pageRect(pagePos, QSizeF(pageSize.width() * zoomFactor,
                                            pageSize.height() * zoomFactor));

            if (viewportRect.intersects(pageRect)) {
                if (firstVisiblePage == -1) firstVisiblePage = i;
                lastVisiblePage = i;
            }
        }
    }

    if (firstVisiblePage != -1) {
        int startPage = qMax(0, firstVisiblePage - 2);
        int endPage = qMin(totalPages - 1, lastVisiblePage + 2);
        for (int i = startPage; i <= endPage; ++i) {
            pagesToCache.insert(i);
        }
    }

    QList<int> pagesList = pagesToCache.values();
    std::sort(pagesList.begin(), pagesList.end());

    connect(m_backgroundCacheTimer, &QTimer::timeout, this, [this, pagesList, totalPages]() mutable {
        static int cacheIndex = 0;

        if (!m_popplerDocument || !m_continuousMode || cacheIndex >= pagesList.size()) {
            if (cacheIndex >= pagesList.size()) {
                m_backgroundCacheTimer->stop();
            }
            return;
        }

        int page = pagesList[cacheIndex];

        if (page >= 0 && page < totalPages) {
            if (page >= m_pageCache.size() || m_pageCache[page].isNull()) {

                QImage pageImage = m_popplerRenderer->renderPage(page, m_zoomSelector->zoomFactor());
                if (!pageImage.isNull()) {
                    if (page >= m_pageCache.size()) {
                        m_pageCache.resize(totalPages);
                    }
                    m_pageCache[page] = pageImage;

                    if (page < m_pageItems.size() && m_pageItems[page] &&
                        std::abs(page - m_currentPage) <= 3) {
                        QPixmap pixmap = QPixmap::fromImage(pageImage);
                        if (QApplication::primaryScreen()) {
                            pixmap.setDevicePixelRatio(QApplication::primaryScreen()->devicePixelRatio());
                        }
                        m_pageItems[page]->setPixmap(pixmap);
                        m_pageItems[page]->setVisible(true);
                    }
                }
            }
        }

        cacheIndex++;

        // Allow UI to breathe
        QCoreApplication::processEvents(QEventLoop::AllEvents, 10);
    });

    m_backgroundCacheTimer->start();
}

void MainWindow::loadVisibleRangeForContinuousMode()
{
    if (!m_continuousMode || !m_popplerDocument) return;

    QRectF viewportRect = ui->graphicsView->mapToScene(
                                              ui->graphicsView->viewport()->rect()).boundingRect();

    int totalPages = m_popplerDocument->numPages();
    qreal zoomFactor = m_zoomSelector->zoomFactor();

    QSet<int> visiblePages;
    QSet<int> pagesToCache;

    for (int i = 0; i < totalPages && i < m_pageItems.size(); ++i) {
        if (m_pageItems[i]) {
            QPointF pagePos = m_pageItems[i]->pos();
            QSizeF pageSize = m_popplerRenderer->getPageSize(i);
            QRectF pageRect(pagePos, QSizeF(pageSize.width() * zoomFactor,
                                            pageSize.height() * zoomFactor));

            if (viewportRect.intersects(pageRect)) {
                visiblePages.insert(i);
            }
        }
    }

    for (int page : visiblePages) {
        pagesToCache.insert(page);
        if (page - 1 >= 0) pagesToCache.insert(page - 1);
        if (page + 1 < totalPages) pagesToCache.insert(page + 1);
    }

    for (int i = 0; i < m_pageCache.size(); ++i) {
        if (!pagesToCache.contains(i) && !m_pageCache[i].isNull()) {
            m_pageCache[i] = QImage();

            if (i < m_pageItems.size() && m_pageItems[i]) {
                m_pageItems[i]->setPixmap(QPixmap());
                m_pageItems[i]->setVisible(false);
            }
        }
    }

    for (int page : visiblePages) {
        renderPageIfNeeded(page, zoomFactor);
    }
}

void MainWindow::renderPageIfNeeded(int page, qreal zoomFactor)
{
    if (page < 0 || page >= m_popplerDocument->numPages()) return;

    if (page < m_pageCache.size() && !m_pageCache[page].isNull()) {
        if (page < m_pageItems.size() && m_pageItems[page] && !m_pageItems[page]->isVisible()) {
            QPixmap pixmap = QPixmap::fromImage(m_pageCache[page]);
            if (QApplication::primaryScreen()) {
                pixmap.setDevicePixelRatio(QApplication::primaryScreen()->devicePixelRatio());
            }
            m_pageItems[page]->setPixmap(pixmap);
            m_pageItems[page]->setVisible(true);
        }
        return;
    }

    static QElapsedTimer renderTimer;
    if (!renderTimer.isValid()) {
        renderTimer.start();
    }


    if (renderTimer.elapsed() < 25) {
        QTimer::singleShot(25, this, [this, page, zoomFactor]() {
            renderPageIfNeeded(page, zoomFactor);
        });
        return;
    }

    renderTimer.restart();

    QImage pageImage = m_popplerRenderer->renderPage(page, zoomFactor);
    if (!pageImage.isNull()) {
        if (page >= m_pageCache.size()) {
            m_pageCache.resize(m_popplerDocument->numPages());
        }
        m_pageCache[page] = pageImage;

        if (page < m_pageItems.size() && m_pageItems[page]) {
            QPixmap pixmap = QPixmap::fromImage(pageImage);
            if (QApplication::primaryScreen()) {
                pixmap.setDevicePixelRatio(QApplication::primaryScreen()->devicePixelRatio());
            }
            m_pageItems[page]->setPixmap(pixmap);
            m_pageItems[page]->setVisible(true);
        }
    }
}

void MainWindow::preRenderPagesForContinuousMode()
{
    if (m_continuousMode) {
        m_preRenderTimer->stop();
        return;
    }

    if (!m_popplerDocument) {
        return;
    }

    int startPage = qMax(0, m_currentPage - 2);
    int endPage = qMin(m_popplerDocument->numPages() - 1, m_currentPage + 2);

    qreal currentZoom = m_zoomSelector->zoomFactor();

    for (int page = startPage; page <= endPage; ++page) {
        if (page >= m_pageCache.size() || m_pageCache[page].isNull()) {
            try {
                QImage pageImage = m_popplerRenderer->renderPage(page, currentZoom);
                if (!pageImage.isNull()) {
                    if (page >= m_pageCache.size()) {
                        m_pageCache.resize(m_popplerDocument->numPages());
                    }
                    m_pageCache[page] = pageImage;
                }
            } catch (...) {
                continue;
            }
        }
    }
}

void MainWindow::renderAllPagesForScrolling()
{
    if (!m_continuousMode || !m_popplerDocument) return;

    int totalPages = m_popplerDocument->numPages();
    qreal zoomFactor = m_zoomSelector->zoomFactor();
    qreal currentY = 0;

    QVector<qreal> pagePositions(totalPages);
    qreal maxWidth = 0;

    for (int i = 0; i < totalPages; ++i) {
        QSizeF pageSize = m_popplerRenderer->getPageSize(i);
        if (!pageSize.isEmpty()) {
            qreal pageWidth = pageSize.width() * zoomFactor;
            qreal pageHeight = pageSize.height() * zoomFactor;

            maxWidth = qMax(maxWidth, pageWidth);
            pagePositions[i] = currentY;
            currentY += pageHeight + 10;
        }
    }

    m_pdfScene->blockSignals(true);
    m_totalPdfHeight = currentY;
    qreal viewportWidth = ui->graphicsView->viewport()->width();

    qreal sceneWidth = qMax(maxWidth, viewportWidth);
    m_pdfScene->setSceneRect(0, 0, sceneWidth, m_totalPdfHeight);

    for (int i = 0; i < totalPages; ++i) {
        if (i < m_pageItems.size() && m_pageItems[i]) {
            QSizeF pageSize = m_popplerRenderer->getPageSize(i);
            qreal pageWidth = pageSize.width() * zoomFactor;

            qreal centerX = (sceneWidth - pageWidth) / 2.0;
            if (centerX < 0) centerX = 0;

            QPointF newPos(centerX, pagePositions[i]);
            m_pageItems[i]->setPos(newPos);

            if (m_pageItems[i]->pixmap().isNull() ||
                qAbs(m_pageItems[i]->pixmap().width() - pageWidth) > 1.0) {
                m_pageItems[i]->setPixmap(QPixmap());
                m_pageItems[i]->setVisible(false);
            }

            m_pageItems[i]->setZValue(i);
        }
    }

    m_pdfScene->blockSignals(false);
    m_pdfScene->update();
    ui->graphicsView->horizontalScrollBar()->setValue(0);

    QTimer::singleShot(50, this, [this]() {
        loadVisibleRangeForContinuousMode();
        updateScrollBars();
    });
}

void MainWindow::clearPageItems()
{
    m_pageItems.clear();
    m_totalPdfHeight = 0;
}

void MainWindow::adjustContinuousViewForPageChange(int page)
{
    if (!m_continuousMode || m_pageItems.isEmpty() || page < 0 || page >= m_pageItems.size()) {
        return;
    }

    QGraphicsPixmapItem *pageItem = m_pageItems[page];
    if (pageItem) {
        qreal pageTop = pageItem->pos().y();
        ui->graphicsView->verticalScrollBar()->setValue(static_cast<int>(pageTop));

        m_currentPage = page;

        if (m_pageSelector) {
            m_pageSelector->setCurrentPage(page);
        }

        if (m_navigator) {
            m_navigator->setCurrentPage(page);
        }
        if (m_pageSelector) {
            m_pageSelector->setCurrentPage(page);
        }
        if (m_selectionHandler) {
            m_selectionHandler->setCurrentPage(page);
        }

        loadVisibleRangeForContinuousMode();
    }
}

void MainWindow::updateContinuousView()
{
    if (m_continuousMode && m_popplerDocument) {
        renderAllPagesForScrolling();
    }
}

void MainWindow::expandAndHighlightChapter(int pageNumber)
{
    if (!m_bookmarkModel) {
        return;
    }

    if (m_proxyModel->sourceModel() == m_searchModel && !m_searchField->text().isEmpty()) {
        return;
    }

    if (m_proxyModel->sourceModel() != m_bookmarkModel) {
        m_proxyModel->setSourceModel(m_bookmarkModel);
        ui->tocTreeView->setHeaderHidden(true);
    }

    QModelIndex sourceIndex = findChapterByPage(pageNumber + 1);
    if (!sourceIndex.isValid()) {
        sourceIndex = findContainingChapter(pageNumber + 1);
        if (!sourceIndex.isValid()) {
            return;
        }
    }

    QModelIndex proxyIndex = m_proxyModel->mapFromSource(sourceIndex);
    if (!proxyIndex.isValid()) {
        return;
    }

    QModelIndex parent = proxyIndex.parent();
    QList<QModelIndex> parentsToExpand;

    while (parent.isValid()) {
        parentsToExpand.prepend(parent);
        parent = parent.parent();
    }

    for (const QModelIndex &parentIndex : parentsToExpand) {
        ui->tocTreeView->expand(parentIndex);
    }

    ui->tocTreeView->expand(proxyIndex);


    ui->tocTreeView->selectionModel()->clear();
    ui->tocTreeView->setCurrentIndex(proxyIndex);
    ui->tocTreeView->selectionModel()->select(
        proxyIndex,
        QItemSelectionModel::ClearAndSelect | QItemSelectionModel::Rows
        );

    ui->tocTreeView->scrollTo(proxyIndex, QAbstractItemView::PositionAtCenter);
    ui->tocTreeView->update();
}

void MainWindow::highlightBookmarkDirectly(const QModelIndex &index)
{
    if (!index.isValid() || !m_bookmarkModel) {
        return;
    }

    if (m_proxyModel->sourceModel() != m_bookmarkModel) {
        m_proxyModel->setSourceModel(m_bookmarkModel);
        ui->tocTreeView->setHeaderHidden(true);
    }

    QModelIndex proxyIndex = m_proxyModel->mapFromSource(index);
    if (!proxyIndex.isValid()) {
        proxyIndex = index;
    }

    QModelIndex parent = proxyIndex.parent();
    QList<QModelIndex> parentsToExpand;

    while (parent.isValid()) {
        parentsToExpand.prepend(parent);
        parent = parent.parent();
    }

    for (const QModelIndex &parentIndex : parentsToExpand) {
        ui->tocTreeView->expand(parentIndex);
    }

    ui->tocTreeView->expand(proxyIndex);

    ui->tocTreeView->selectionModel()->clear();
    ui->tocTreeView->setCurrentIndex(proxyIndex);
    ui->tocTreeView->selectionModel()->select(
        proxyIndex,
        QItemSelectionModel::ClearAndSelect | QItemSelectionModel::Rows
        );

    ui->tocTreeView->scrollTo(proxyIndex, QAbstractItemView::PositionAtCenter);
    ui->tocTreeView->update();
}

QModelIndex MainWindow::findContainingChapter(int pageNumber)
{
    if (!m_bookmarkModel) return QModelIndex();

    QModelIndex bestMatch;
    int bestMatchPage = -1;

    std::function<void(const QModelIndex&)> findDeepestMatch = [&](const QModelIndex &parent) {
        int rowCount = m_bookmarkModel->rowCount(parent);

        for (int row = 0; row < rowCount; ++row) {
            QModelIndex index = m_bookmarkModel->index(row, 0, parent);
            if (!index.isValid()) continue;

            int itemPage = index.data(Qt::UserRole).toInt();

            if (itemPage > 0 && itemPage <= pageNumber) {
                if (itemPage > bestMatchPage) {
                    bestMatch = index;
                    bestMatchPage = itemPage;
                }
            }

            if (m_bookmarkModel->hasChildren(index)) {
                findDeepestMatch(index);
            }
        }
    };

    findDeepestMatch(QModelIndex());
    return bestMatch;
}

QModelIndex MainWindow::findChapterByPage(int pageNumber, const QModelIndex &parent)
{
    if (!m_bookmarkModel) {
        return QModelIndex();
    }

    QModelIndex sourceParent = parent.isValid() ? parent : QModelIndex();
    int rowCount = m_bookmarkModel->rowCount(sourceParent);

    QModelIndex bestMatch;
    int bestMatchPage = -1;

    for (int row = 0; row < rowCount; ++row) {
        QModelIndex index = m_bookmarkModel->index(row, 0, sourceParent);

        if (!index.isValid()) continue;
        int itemPage = index.data(Qt::UserRole).toInt();
        if (itemPage <= 0) {
            if (m_bookmarkModel->hasChildren(index)) {
                QModelIndex childResult = findChapterByPage(pageNumber, index);
                if (childResult.isValid()) {
                    return childResult;
                }
            }
            continue;
        }

        if (itemPage == pageNumber) {
            return index;
        }

        if (itemPage <= pageNumber) {
            bool isContainingChapter = false;

            if (row < rowCount - 1) {
                QModelIndex nextIndex = m_bookmarkModel->index(row + 1, 0, sourceParent);
                int nextPage = nextIndex.data(Qt::UserRole).toInt();

                if (nextPage > 0 && nextPage > pageNumber) {
                    isContainingChapter = true;
                }
            } else {
                isContainingChapter = true;
            }

            if (isContainingChapter && itemPage > bestMatchPage) {
                bestMatch = index;
                bestMatchPage = itemPage;
            }
        }

        if (m_bookmarkModel->hasChildren(index)) {
            QModelIndex childResult = findChapterByPage(pageNumber, index);
            if (childResult.isValid()) {
                int childPage = childResult.data(Qt::UserRole).toInt();
                if (childPage > bestMatchPage) {
                    bestMatch = childResult;
                    bestMatchPage = childPage;
                }
            }
        }
    }

    return bestMatch;
}
//===========================================================================================
void MainWindow::loadBookmarks()
{
    m_bookmarkModel->clear();
    if (!m_popplerDocument) return;

    QList<Poppler::OutlineItem> outline = m_popplerDocument->outline();
    if (outline.isEmpty()) return;

    std::function<void(QStandardItem*, const QList<Poppler::OutlineItem>&)> processOutline;
    processOutline = [&](QStandardItem *parent, const QList<Poppler::OutlineItem> &items) {
        for (const Poppler::OutlineItem &item : items) {
            QStandardItem *newItem = new QStandardItem(item.name());
            newItem->setEditable(false);

            QSharedPointer<const Poppler::LinkDestination> destination = item.destination();
            if (destination && destination->pageNumber() > 0) {
                newItem->setData(destination->pageNumber(), Qt::UserRole);
            }

            parent->appendRow(newItem);

            if (!item.children().isEmpty()) {
                processOutline(newItem, item.children());
            }
        }
    };

    QStandardItem *root = m_bookmarkModel->invisibleRootItem();
    processOutline(root, outline);
}

void MainWindow::loadManuals(const QString &language)
{
    QString exeDir = QCoreApplication::applicationDirPath();
    QString jsonPath = QDir(exeDir).filePath("manuals.json");

    // Only use custom path if it was explicitly set and file exists
    if (!m_customJsonPath.isEmpty() && QFile::exists(m_customJsonPath)) {
        if (m_customJsonPath.contains(exeDir, Qt::CaseInsensitive)) {
            jsonPath = m_customJsonPath;
        } else {
            m_customJsonPath.clear();
        }
    }

    if (!QFile::exists(jsonPath)) {
        QString altJsonPath = QDir(exeDir).filePath("FV_Manuals.json");
        if (QFile::exists(altJsonPath)) {
            jsonPath = altJsonPath;
            m_customJsonPath = jsonPath;
        }
    }

    if (!QFile::exists(jsonPath)) {
        statusBar()->showMessage(tr("Manuals JSON not found"), 2000);
        return;
    }

    int currentBookId = -1;
    if (!m_currentManualPath.isEmpty()) {
        QFile file(jsonPath);
        if (file.open(QIODevice::ReadOnly)) {
            QJsonDocument doc = QJsonDocument::fromJson(file.readAll());
            QJsonObject rootObj = doc.object();
            QJsonArray manuals = rootObj["manual_list"].toArray();

            QString currentBaseName = QFileInfo(m_currentManualPath).baseName();
            for (const QJsonValue &value : std::as_const(manuals)) {
                QJsonObject manual = value.toObject();
                QString manualPath = QDir(QCoreApplication::applicationDirPath())
                                         .absoluteFilePath(manual["path"].toString());
                if (QFileInfo(manualPath).baseName() == currentBaseName) {
                    currentBookId = manual["bookid"].toInt();
                    break;
                }
            }
        }
    }

    m_manualLoader->loadFromJson(jsonPath, language);

    if (currentBookId != -1) {
        loadManualByBookIdAndLanguage(currentBookId, language);
    }
}

void MainWindow::jumpToChapterByIndex(int chapterIndex)
{
    QSortFilterProxyModel *proxyModel = qobject_cast<QSortFilterProxyModel*>(ui->tocTreeView->model());
    if (!proxyModel) {
        return;
    }

    QStandardItemModel *bookmarkModel = qobject_cast<QStandardItemModel*>(proxyModel->sourceModel());
    if (!bookmarkModel) {
        return;
    }

    QModelIndexList chapters;
    for (int i = 0; i < bookmarkModel->rowCount(); ++i) {
        chapters.append(bookmarkModel->index(i, 0));
    }

    if (chapterIndex >= 0 && chapterIndex < chapters.size()) {
        QModelIndex sourceIndex = chapters[chapterIndex];
        QModelIndex proxyIndex = proxyModel->mapFromSource(sourceIndex);

        if (proxyIndex.isValid()) {
            QString chapterTitle = bookmarkModel->data(sourceIndex, Qt::DisplayRole).toString();
            setWindowTitle(tr("ManualViewer_V%1 - %2 - %3")
                               .arg(QCoreApplication::applicationVersion(), m_currentManualName, chapterTitle));

            ui->tocTreeView->setCurrentIndex(proxyIndex);
            ui->tocTreeView->scrollTo(proxyIndex);

            bookmarkSelected(proxyIndex);
        } else {
            bookmarkSelected(sourceIndex);
        }
    }
    else {
        for (int i = 0; i < chapters.size(); ++i) {
            QModelIndex sourceIndex = chapters[i];
            QString title = bookmarkModel->data(sourceIndex, Qt::DisplayRole).toString();
            qDebug() << "Chapter" << i << ":" << title;
        }
    }
}

void MainWindow::loadCustomManualsJson(const QString &jsonPath)
{
    m_customJsonPath = jsonPath;

    QFile file(jsonPath);
    if (!file.open(QIODevice::ReadOnly)) {
        QMessageBox::warning(this, tr("Error"),
                             tr("Could not open JSON file: %1").arg(jsonPath));
        return;
    }

    QJsonDocument doc = QJsonDocument::fromJson(file.readAll());
    if (doc.isNull()) {
        QMessageBox::warning(this, tr("Error"),
                             tr("Invalid JSON format in: %1").arg(jsonPath));
        return;
    }

    QJsonObject rootObj = doc.object();
    m_manuals = rootObj["manual_list"].toArray();

    QString currentLang = m_languageComboBox->currentData().toString();

    m_currentManualPath.clear();
    m_currentManualName.clear();
    m_currentBookId = -1;

    if (m_popplerDocument) {
        delete m_popplerDocument;
        m_popplerDocument = nullptr;
    }

    if (m_pdfScene) {
        m_pdfScene->clear();
        m_currentPageItem = nullptr;
    }

    clearPageItems();
    m_pageCache.clear();
    m_currentPage = 0;

    m_manualLoader->loadFromJson(jsonPath, currentLang);

    QList<QToolButton*> buttons = ui->toolBar->findChildren<QToolButton*>();
    for (QToolButton *button : std::as_const(buttons)) {
        if (button->defaultAction() == ui->actiondropdown) {
            button->setText(tr("Manuals"));
            break;
        }
    }

    setWindowTitle(tr("Manual Viewer - %1").arg(QFileInfo(jsonPath).fileName()));

    statusBar()->showMessage(tr("Loaded %1 manuals from %2")
                                 .arg(m_manuals.size())
                                 .arg(QFileInfo(jsonPath).fileName()),
                             3000);

    if (m_manuals.size() > 0) {
        for (const QJsonValue &value : std::as_const(m_manuals)) {
            QJsonObject manual = value.toObject();
            if (manual["language"].toString() == currentLang) {
                QString fullPath = QDir(QCoreApplication::applicationDirPath())
                .absoluteFilePath(manual["path"].toString());

                if (QFile::exists(fullPath)) {
                    m_currentManualName = manual["manual_name"].toString();
                    m_currentBookId = manual["bookid"].toInt();

                    for (QToolButton *button : std::as_const(buttons)) {
                        if (button->defaultAction() == ui->actiondropdown) {
                            button->setText(m_currentManualName);
                            break;
                        }
                    }

                    open(QUrl::fromLocalFile(fullPath));
                    break;
                }
            }
        }
    }

    ui->graphicsView->update();
    repaint();
}

void MainWindow::handleCommandLineArguments(const QString &language, int bookId, int chapterIndex, int pageIndex, int jumpPage, const QString &key, const QString &prefixKey)
{
    QString jsonPath = m_customJsonPath.isEmpty()
    ? QCoreApplication::applicationDirPath() + "/manuals.json"
    : m_customJsonPath;

    QFile file(jsonPath);
    if (!file.open(QIODevice::ReadOnly)) {
        QString altJsonPath = QCoreApplication::applicationDirPath() + "/FV_Manuals.json";
        if (QFile::exists(altJsonPath)) {
            jsonPath = altJsonPath;
            file.setFileName(jsonPath);
            if (!file.open(QIODevice::ReadOnly)) {
                QMessageBox::warning(this, tr("Error"),
                                     tr("Could not open manuals.json or FV_Manuals.json"));
                return;
            }
        } else {
            QMessageBox::warning(this, tr("Error"),
                                 tr("Could not open manuals.json or FV_Manuals.json"));
            return;
        }
    }

    QJsonDocument doc = QJsonDocument::fromJson(file.readAll());
    QJsonObject root = doc.object();
    QJsonArray manuals = root["manual_list"].toArray();

    bool manualFound = false;

    for (const QJsonValue &value : std::as_const(manuals)) {
        QJsonObject manual = value.toObject();
        if (manual["language"].toString() == language &&
            manual["bookid"].toInt() == bookId) {

            QString fullPath = QDir(QCoreApplication::applicationDirPath())
            .absoluteFilePath(manual["path"].toString());

            if (!QFile::exists(fullPath)) {
                QMessageBox::warning(this, tr("Error"),
                                     tr("PDF file not found: %1").arg(fullPath));
                return;
            }

            manualFound = true;
            m_customJsonPath = jsonPath;

            open(QUrl::fromLocalFile(fullPath));
            updateLanguageComboBox(language);

            m_manualLoader->loadFromJson(jsonPath, language);

            QString manualName = manual["manual_name"].toString();
            QJsonArray chapters = manual["chapters"].toArray();

            // Handle key-based search first
            if (!prefixKey.isEmpty()) {
                int delay = m_continuousMode ? 1000 : 500;

                QTimer::singleShot(delay, this, [this, prefixKey, chapterIndex, manualName, chapters]() {
                    int targetPage = -1;
                    QString foundTitle;

                    for (const QJsonValue &chapterValue : chapters) {
                        QJsonObject chapter = chapterValue.toObject();
                        QString title = chapter["title"].toString();

                        if (title.startsWith(prefixKey, Qt::CaseInsensitive)) {
                            if (chapterIndex >= 0) {
                                if (chapter["chapter"].toInt() == chapterIndex) {
                                    targetPage = chapter["page"].toInt() - 1;
                                    foundTitle = title;
                                    break;
                                }
                            } else {
                                targetPage = chapter["page"].toInt() - 1;
                                foundTitle = title;
                                break;
                            }
                        }
                    }

                    if (targetPage >= 0) {
                        setWindowTitle(tr("ManualViewer_V%1 - %2 - %3 (Prefix: %4)")
                                           .arg(QCoreApplication::applicationVersion(), manualName, foundTitle, prefixKey));
                        pageSelected(targetPage);
                        QTimer::singleShot(800, this, [this, targetPage]() {
                            expandAndHighlightChapter(targetPage);
                        });
                    } else {
                        qWarning() << "Prefix key" << prefixKey << "not found at beginning of any title";
                        statusBar()->showMessage(tr("Prefix '%1' not found").arg(prefixKey), 3000);
                    }
                });
                return;
            }

            // Handle key-based search (contains matching)
            if (!key.isEmpty()) {
                int delay = m_continuousMode ? 1000 : 500;

                QTimer::singleShot(delay, this, [this, key, chapterIndex, manualName, chapters]() {
                    int targetPage = -1;
                    QString foundTitle;

                    for (const QJsonValue &chapterValue : chapters) {
                        QJsonObject chapter = chapterValue.toObject();
                        QString title = chapter["title"].toString();

                        // Contains matching - check if title CONTAINS the key
                        if (title.contains(key, Qt::CaseInsensitive)) {
                            if (chapterIndex >= 0) {
                                if (chapter["chapter"].toInt() == chapterIndex) {
                                    targetPage = chapter["page"].toInt() - 1;
                                    foundTitle = title;
                                    break;
                                }
                            } else {
                                targetPage = chapter["page"].toInt() - 1;
                                foundTitle = title;
                                break;
                            }
                        }
                    }

                    if (targetPage >= 0) {
                        setWindowTitle(tr("ManualViewer_V%1 - %2 - %3 (Key: %4)")
                                           .arg(QCoreApplication::applicationVersion(), manualName, foundTitle, key));
                        pageSelected(targetPage);
                        QTimer::singleShot(800, this, [this, targetPage]() {
                            expandAndHighlightChapter(targetPage);
                        });
                    } else {
                        qWarning() << "Key" << key << "not found";
                        statusBar()->showMessage(tr("Key '%1' not found").arg(key), 3000);
                    }
                });
                return;
            }

            if (chapterIndex >= 0) {
                int delay = m_continuousMode ? 1000 : 500;

                QTimer::singleShot(delay, this, [this, chapterIndex, manualName, chapters, delay]() {
                    bool chapterFound = false;

                    for (const QJsonValue &chapterValue : chapters) {
                        QJsonObject chapter = chapterValue.toObject();

                        if (chapter["chapter"].toInt() == chapterIndex) {
                            int targetPage = chapter["page"].toInt() - 1;
                            QString title = chapter["title"].toString();

                            setWindowTitle(tr("ManualViewer_V%1 - %2 - %3 (Chapter %4)")
                                               .arg(QCoreApplication::applicationVersion(), manualName, title)
                                               .arg(chapterIndex));

                            pageSelected(targetPage);

                            QTimer::singleShot(800, this, [this, targetPage]() {
                                expandAndHighlightChapter(targetPage);
                            });

                            chapterFound = true;
                            break;
                        }
                    }

                    if (!chapterFound) {
                        qWarning() << "Chapter" << chapterIndex << "not found";
                        statusBar()->showMessage(
                            tr("Chapter %1 not found").arg(chapterIndex), 3000);
                    }
                });
            }
            else if (pageIndex >= 0) {
                int delay = m_continuousMode ? 1000 : 500;

                QTimer::singleShot(delay, this, [this, pageIndex, manualName, chapters, delay]() {
                    bool pageFound = false;

                    for (const QJsonValue &chapterValue : chapters) {
                        QJsonObject chapter = chapterValue.toObject();

                        if (chapter["index"].toInt() == pageIndex) {
                            int targetPage = chapter["page"].toInt() - 1;
                            QString title = chapter["title"].toString();

                            setWindowTitle(tr("ManualViewer_V%1 - %2 - %3")
                                               .arg(QCoreApplication::applicationVersion(), manualName, title));

                            pageSelected(targetPage);

                            QTimer::singleShot(800, this, [this, targetPage]() {
                                expandAndHighlightChapter(targetPage);
                            });

                            pageFound = true;
                            break;
                        }
                    }

                    if (!pageFound) {
                        qWarning() << "Index" << pageIndex << "not found";
                    }
                });
            }
            else if (jumpPage >= 0) {
                int delay = m_continuousMode ? 1000 : 500;
                QTimer::singleShot(delay, this, [this, jumpPage, manualName]() {
                    int targetPage = jumpPage - 1;
                    setWindowTitle(tr("ManualViewer_V%1 - %2 - Page %3")
                                       .arg(QCoreApplication::applicationVersion(), manualName)
                                       .arg(jumpPage));
                    pageSelected(targetPage);
                    QTimer::singleShot(800, this, [this, targetPage]() {
                        expandAndHighlightChapter(targetPage);
                    });
                });
            }

            break;
        }
    }
    if (!manualFound) {
        QMessageBox::warning(this, tr("Error"),
                             tr("Manual not found for language: %1, book ID: %2 in %3")
                                 .arg(language)
                                 .arg(bookId)
                                 .arg(jsonPath));
    }
}

// /////////////////////////////////////////////////////////////////////////////////////////////////
//all_actions_performed

bool MainWindow::eventFilter(QObject *obj, QEvent *event)
{
    if (obj == ui->tocTreeView->viewport() &&
        event->type() == QEvent::Wheel)
    {
        return false;
    }

    if (obj == ui->graphicsView->viewport() &&
        event->type() == QEvent::Wheel)
    {
        QWheelEvent *wheelEvent =
            static_cast<QWheelEvent*>(event);

        if (wheelEvent->modifiers() &
            Qt::ControlModifier)
        {
            QCoreApplication::sendEvent(
                this,
                wheelEvent
                );

            return true;
        }
    }
    return QMainWindow::eventFilter(obj, event);
}

void MainWindow::wheelEvent(QWheelEvent *event)
{
    if (event->modifiers() & Qt::ControlModifier) {
        if (m_isZooming) {
            event->accept();
            return;
        }

        const QPoint angleDelta = event->angleDelta();
        if (!angleDelta.isNull() && angleDelta.y() != 0) {
            m_isZooming = true;

            double currentZoom = m_zoomSelector->zoomFactor();
            double newZoom = currentZoom;

            if (angleDelta.y() > 0) {
                newZoom = qMin(currentZoom * 1.1, 3.5);
            } else {
                newZoom = qMax(currentZoom / 1.1, 0.1);
            }

            if (newZoom != currentZoom) {
                int savedPage = m_currentPage;
                qreal relativeY = 0;

                if (m_continuousMode && savedPage >= 0 && savedPage < m_pageItems.size() && m_pageItems[savedPage]) {
                    QGraphicsPixmapItem *pageItem = m_pageItems[savedPage];
                    qreal pageTop = pageItem->pos().y();
                    qreal pageHeight = pageItem->boundingRect().height();
                    int currentScrollPos = ui->graphicsView->verticalScrollBar()->value();

                    if (pageHeight > 0) {
                        relativeY = (currentScrollPos - pageTop) / pageHeight;
                        relativeY = qBound(0.0, relativeY, 1.0);
                    }
                }

                qreal relativeX = 0.5;
                if (m_continuousMode && savedPage >= 0 && savedPage < m_pageItems.size() && m_pageItems[savedPage]) {
                    QGraphicsPixmapItem *pageItem = m_pageItems[savedPage];
                    qreal pageWidth = pageItem->boundingRect().width();
                    int currentHScroll = ui->graphicsView->horizontalScrollBar()->value();
                    qreal pageLeft = pageItem->pos().x();

                    if (pageWidth > 0) {
                        relativeX = (currentHScroll + ui->graphicsView->viewport()->width() / 2 - pageLeft) / pageWidth;
                        relativeX = qBound(0.0, relativeX, 1.0);
                    }
                }

                if (m_zoomSelector->zoomMode() != QPdfView::ZoomMode::Custom) {
                    m_zoomSelector->setZoomMode(QPdfView::ZoomMode::Custom);
                }
                m_zoomSelector->setZoomFactor(newZoom);

                static QTimer* renderTimer = nullptr;
                if (!renderTimer) {
                    renderTimer = new QTimer(this);
                    renderTimer->setSingleShot(true);
                    renderTimer->setInterval(60);
                }

                disconnect(renderTimer, &QTimer::timeout, this, nullptr);
                connect(renderTimer, &QTimer::timeout, this, [this, savedPage, relativeY, relativeX]() {
                    if (m_continuousMode) {
                        for (int i = 0; i < m_pageCache.size(); ++i) {
                            m_pageCache[i] = QImage();
                        }
                        renderAllPagesForScrolling();

                        if (savedPage >= 0 && savedPage < m_pageItems.size() && m_pageItems[savedPage]) {
                            QGraphicsPixmapItem *pageItem = m_pageItems[savedPage];
                            qreal pageTop = pageItem->pos().y();
                            qreal pageHeight = pageItem->boundingRect().height();

                            int newScrollPos = static_cast<int>(pageTop + (relativeY * pageHeight));
                            newScrollPos = qBound(0, newScrollPos, ui->graphicsView->verticalScrollBar()->maximum());
                            ui->graphicsView->verticalScrollBar()->setValue(newScrollPos);

                            qreal pageWidth = pageItem->boundingRect().width();
                            qreal pageLeft = pageItem->pos().x();
                            int newHScrollPos = static_cast<int>(pageLeft + (relativeX * pageWidth) - ui->graphicsView->viewport()->width() / 2);
                            newHScrollPos = qBound(0, newHScrollPos, ui->graphicsView->horizontalScrollBar()->maximum());
                            ui->graphicsView->horizontalScrollBar()->setValue(newHScrollPos);

                            m_currentPage = savedPage;
                            if (m_pageSelector) {
                                m_pageSelector->setCurrentPage(savedPage);
                            }
                            if (m_navigator) {
                                m_navigator->setCurrentPage(savedPage);
                            }
                            if (m_selectionHandler) {
                                m_selectionHandler->setCurrentPage(savedPage);
                            }
                        }
                    } else {
                        if (m_currentPage < m_pageCache.size()) {
                            m_pageCache[m_currentPage] = QImage();
                        }
                        renderPage(m_currentPage);
                    }

                    if (!m_currentSearchText.isEmpty()) {
                        QTimer::singleShot(80, this, [this]() {
                            if (m_popplerDocument) {
                                if (m_continuousMode) {
                                    highlightSearchResultOnCachedPage(m_currentPage, m_currentSearchText);
                                } else {
                                    highlightCurrentPageSearchResults(m_currentSearchText);
                                }
                            }
                        });
                    }
                });

                renderTimer->start();
            }

            m_isZooming = false;
            event->accept();
            return;
        }
    } else if (!m_continuousMode) {
        if (!ui->graphicsView->underMouse() && !ui->graphicsView->hasFocus()) {
            QMainWindow::wheelEvent(event);
            return;
        }
        QWidget *widgetUnderMouse = QApplication::widgetAt(QCursor::pos());
        bool mouseOverGraphicsView = widgetUnderMouse &&
                                     (widgetUnderMouse == ui->graphicsView->viewport() ||
                                      widgetUnderMouse == ui->graphicsView);

        if (mouseOverGraphicsView) {
            QScrollBar *vScrollBar = ui->graphicsView->verticalScrollBar();
            if (vScrollBar) {
                int currentValue = vScrollBar->value();
                int maxValue = vScrollBar->maximum();
                int minValue = vScrollBar->minimum();

                bool atTopAndScrollingUp = (currentValue == minValue && event->angleDelta().y() > 0);
                bool atBottomAndScrollingDown = (currentValue == maxValue && event->angleDelta().y() < 0);

                if (atTopAndScrollingUp && m_currentPage > 0) {
                    onPageUp();
                    event->accept();
                    return;
                } else if (atBottomAndScrollingDown && m_popplerDocument &&
                           m_currentPage < m_popplerDocument->numPages() - 1) {
                    onPageDown();
                    event->accept();
                    return;
                }
            }
        }
    }
    QMainWindow::wheelEvent(event);
}

void MainWindow::keyPressEvent(QKeyEvent *event)
{
    switch (event->key()) {
    case Qt::Key_F:
        if (event->modifiers() & Qt::ControlModifier) {
            m_searchField->setFocus();
            m_searchField->selectAll();
        }
        break;
    case Qt::Key_O:
        if (event->modifiers() & Qt::ControlModifier) {
            on_actionLoad_PDF_triggered();
        }
        break;
    default:
        QMainWindow::keyPressEvent(event);
    }
}

void MainWindow::on_actionLoad_PDF_triggered()
{
    QString filePath = QFileDialog::getOpenFileName(this, tr("Open PDF"), "", tr("PDF Files (*.pdf)"));
    if (!filePath.isEmpty())
        open(QUrl::fromLocalFile(filePath));
}

void MainWindow::on_actionPrevious_triggered()
{
    if (!m_searchField->text().isEmpty() && m_currentPage > 0) {
        int newPage = m_currentPage - 1;
        m_currentPage = newPage;

        if (m_navigator) {
            m_navigator->setCurrentPage(newPage);
        }

        if (m_selectionHandler) {
            m_selectionHandler->setCurrentPage(m_currentPage);
        }
        expandAndHighlightChapter(newPage);
        highlightCurrentPageSearchResults(m_searchField->text());
        return;
    }

    if (m_currentPage > 0) {
        int newPage = m_currentPage - 1;

        if (m_continuousMode) {
            m_currentPage = newPage;
            if (m_navigator) m_navigator->setCurrentPage(newPage);
            if (m_selectionHandler) m_selectionHandler->setCurrentPage(m_currentPage);
            expandAndHighlightChapter(newPage);

            adjustContinuousViewForPageChange(newPage);

            if (newPage < m_pageItems.size() && m_pageItems[newPage]) {
                if (m_pageItems[newPage]->pixmap().isNull()) {
                    QImage pageImage = m_popplerRenderer->renderPage(newPage, m_zoomSelector->zoomFactor());
                    if (!pageImage.isNull()) {
                        QPixmap pixmap = QPixmap::fromImage(pageImage);
                        if (QApplication::primaryScreen()) {
                            pixmap.setDevicePixelRatio(QApplication::primaryScreen()->devicePixelRatio());
                        }
                        m_pageItems[newPage]->setPixmap(pixmap);
                        m_pageItems[newPage]->setVisible(true);
                    }
                }
            }
        } else if (m_currentPageItem) {
            // Smooth fade out
            QGraphicsOpacityEffect *effect = new QGraphicsOpacityEffect();
            m_currentPageItem->setGraphicsEffect(effect);

            QPropertyAnimation *fadeOut = new QPropertyAnimation(effect, "opacity");
            fadeOut->setDuration(100);
            fadeOut->setStartValue(1.0);
            fadeOut->setEndValue(0.5);
            fadeOut->setEasingCurve(QEasingCurve::Linear);
            fadeOut->start(QAbstractAnimation::DeleteWhenStopped);

            QTimer::singleShot(100, this, [this, newPage]() {
                m_currentPage = newPage;

                if (m_navigator) m_navigator->setCurrentPage(newPage);
                if (m_selectionHandler) m_selectionHandler->setCurrentPage(m_currentPage);
                expandAndHighlightChapter(newPage);

                renderPage(newPage);

                // Smooth fade in
                if (m_currentPageItem) {
                    QGraphicsOpacityEffect *effectIn = new QGraphicsOpacityEffect();
                    m_currentPageItem->setGraphicsEffect(effectIn);
                    effectIn->setOpacity(0.0);

                    QPropertyAnimation *fadeIn = new QPropertyAnimation(effectIn, "opacity");
                    fadeIn->setDuration(100);
                    fadeIn->setStartValue(0.5);
                    fadeIn->setEndValue(1.0);
                    fadeIn->setEasingCurve(QEasingCurve::Linear);
                    fadeIn->start(QAbstractAnimation::DeleteWhenStopped);
                }

                // Scroll to top
                QTimer::singleShot(50, this, [this]() {
                    if (ui->graphicsView->verticalScrollBar()) {
                        ui->graphicsView->verticalScrollBar()->setValue(
                            ui->graphicsView->verticalScrollBar()->maximum()
                            );
                    }
                });
            });
        } else {
            m_currentPage = newPage;
            if (m_navigator) m_navigator->setCurrentPage(newPage);
            if (m_selectionHandler) m_selectionHandler->setCurrentPage(m_currentPage);

            expandAndHighlightChapter(newPage);
            renderPage(newPage);

            QTimer::singleShot(50, this, [this]() {
                if (ui->graphicsView->verticalScrollBar()) {
                    ui->graphicsView->verticalScrollBar()->setValue(
                        ui->graphicsView->verticalScrollBar()->maximum()
                        );
                }
            });
        }
    } else {
        statusBar()->showMessage(tr("Already at first page"), 2000);
    }
}

void MainWindow::on_actionNext_triggered()
{
    if (!m_searchField->text().isEmpty() && m_currentPage < documentPageCount() - 1) {
        int newPage = m_currentPage + 1;
        m_currentPage = newPage;

        if (m_navigator) {
            m_navigator->setCurrentPage(newPage);
        }

        if (m_selectionHandler) {
            m_selectionHandler->setCurrentPage(m_currentPage);
        }
        expandAndHighlightChapter(newPage);
        highlightCurrentPageSearchResults(m_searchField->text());
        return;
    }

    if (m_currentPage < documentPageCount() - 1) {
        int newPage = m_currentPage + 1;

        if (m_continuousMode) {
            m_currentPage = newPage;
            if (m_navigator) m_navigator->setCurrentPage(newPage);
            if (m_selectionHandler) m_selectionHandler->setCurrentPage(m_currentPage);
            expandAndHighlightChapter(newPage);

            adjustContinuousViewForPageChange(newPage);

            if (newPage < m_pageItems.size() && m_pageItems[newPage]) {
                if (m_pageItems[newPage]->pixmap().isNull()) {
                    QImage pageImage = m_popplerRenderer->renderPage(newPage, m_zoomSelector->zoomFactor());
                    if (!pageImage.isNull()) {
                        QPixmap pixmap = QPixmap::fromImage(pageImage);
                        if (QApplication::primaryScreen()) {
                            pixmap.setDevicePixelRatio(QApplication::primaryScreen()->devicePixelRatio());
                        }
                        m_pageItems[newPage]->setPixmap(pixmap);
                        m_pageItems[newPage]->setVisible(true);
                    }
                }
            }
        } else if (m_currentPageItem) {
            // Smooth fade out
            QGraphicsOpacityEffect *effect = new QGraphicsOpacityEffect();
            m_currentPageItem->setGraphicsEffect(effect);

            QPropertyAnimation *fadeOut = new QPropertyAnimation(effect, "opacity");
            fadeOut->setDuration(100);
            fadeOut->setStartValue(1.0);
            fadeOut->setEndValue(0.5);
            fadeOut->setEasingCurve(QEasingCurve::Linear);
            fadeOut->start(QAbstractAnimation::DeleteWhenStopped);

            QTimer::singleShot(100, this, [this, newPage]() {
                m_currentPage = newPage;

                if (m_navigator) m_navigator->setCurrentPage(newPage);
                if (m_selectionHandler) m_selectionHandler->setCurrentPage(m_currentPage);
                expandAndHighlightChapter(newPage);

                renderPage(newPage);

                // Smooth fade in
                if (m_currentPageItem) {
                    QGraphicsOpacityEffect *effectIn = new QGraphicsOpacityEffect();
                    m_currentPageItem->setGraphicsEffect(effectIn);
                    effectIn->setOpacity(0.0);

                    QPropertyAnimation *fadeIn = new QPropertyAnimation(effectIn, "opacity");
                    fadeIn->setDuration(100);
                    fadeIn->setStartValue(0.5);
                    fadeIn->setEndValue(1.0);
                    fadeIn->setEasingCurve(QEasingCurve::Linear);
                    fadeIn->start(QAbstractAnimation::DeleteWhenStopped);
                }

                // Scroll to top
                QTimer::singleShot(50, this, [this]() {
                    scrollToTop();
                });
            });
        } else {
            m_currentPage = newPage;
            if (m_navigator) m_navigator->setCurrentPage(newPage);
            if (m_selectionHandler) m_selectionHandler->setCurrentPage(m_currentPage);

            expandAndHighlightChapter(newPage);
            renderPage(newPage);

            QTimer::singleShot(50, this, [this]() {
                scrollToTop();
            });
        }
    } else {
        statusBar()->showMessage(tr("Already at last page"), 2000);
    }
}

void MainWindow::onPageUp()
{
    if (m_currentPage > 0) {
        int newPage = m_currentPage - 1;

        if (m_continuousMode) {
            m_currentPage = newPage;
            if (m_navigator) m_navigator->setCurrentPage(newPage);
            if (m_selectionHandler) m_selectionHandler->setCurrentPage(m_currentPage);
            expandAndHighlightChapter(newPage);

            adjustContinuousViewForPageChange(newPage);

            if (newPage < m_pageItems.size() && m_pageItems[newPage]) {
                if (m_pageItems[newPage]->pixmap().isNull()) {
                    QImage pageImage = m_popplerRenderer->renderPage(newPage, m_zoomSelector->zoomFactor());
                    if (!pageImage.isNull()) {
                        QPixmap pixmap = QPixmap::fromImage(pageImage);
                        if (QApplication::primaryScreen()) {
                            pixmap.setDevicePixelRatio(QApplication::primaryScreen()->devicePixelRatio());
                        }
                        m_pageItems[newPage]->setPixmap(pixmap);
                        m_pageItems[newPage]->setVisible(true);
                    }
                }
            }
        } else if (m_currentPageItem) {
            // Smooth fade out
            QGraphicsOpacityEffect *effect = new QGraphicsOpacityEffect();
            m_currentPageItem->setGraphicsEffect(effect);

            QPropertyAnimation *fadeOut = new QPropertyAnimation(effect, "opacity");
            fadeOut->setDuration(100);
            fadeOut->setStartValue(1.0);
            fadeOut->setEndValue(0.5);
            fadeOut->setEasingCurve(QEasingCurve::Linear);
            fadeOut->start(QAbstractAnimation::DeleteWhenStopped);

            QTimer::singleShot(100, this, [this, newPage]() {
                m_currentPage = newPage;

                if (m_navigator) m_navigator->setCurrentPage(newPage);
                if (m_selectionHandler) m_selectionHandler->setCurrentPage(m_currentPage);
                expandAndHighlightChapter(newPage);

                renderPage(newPage);

                // Smooth fade in
                if (m_currentPageItem) {
                    QGraphicsOpacityEffect *effectIn = new QGraphicsOpacityEffect();
                    m_currentPageItem->setGraphicsEffect(effectIn);
                    effectIn->setOpacity(0.0);

                    QPropertyAnimation *fadeIn = new QPropertyAnimation(effectIn, "opacity");
                    fadeIn->setDuration(100);
                    fadeIn->setStartValue(0.5);
                    fadeIn->setEndValue(1.0);
                    fadeIn->setEasingCurve(QEasingCurve::Linear);
                    fadeIn->start(QAbstractAnimation::DeleteWhenStopped);
                }

                QTimer::singleShot(50, this, [this]() {
                    if (ui->graphicsView->verticalScrollBar()) {
                        ui->graphicsView->verticalScrollBar()->setValue(
                            ui->graphicsView->verticalScrollBar()->maximum()
                            );
                    }
                });
            });
        } else {
            m_currentPage = newPage;
            if (m_navigator) m_navigator->setCurrentPage(newPage);
            if (m_selectionHandler) m_selectionHandler->setCurrentPage(m_currentPage);

            expandAndHighlightChapter(newPage);
            renderPage(newPage);
            QTimer::singleShot(50, this, [this]() {
                if (ui->graphicsView->verticalScrollBar()) {
                    ui->graphicsView->verticalScrollBar()->setValue(
                        ui->graphicsView->verticalScrollBar()->maximum()
                        );
                }
            });
        }
    }
}

void MainWindow::onPageDown()
{
    if (m_popplerDocument && m_currentPage < m_popplerDocument->numPages() - 1) {
        int newPage = m_currentPage + 1;

        if (m_continuousMode) {
            m_currentPage = newPage;
            if (m_navigator) m_navigator->setCurrentPage(newPage);
            if (m_selectionHandler) m_selectionHandler->setCurrentPage(m_currentPage);
            expandAndHighlightChapter(newPage);

            adjustContinuousViewForPageChange(newPage);

            if (newPage < m_pageItems.size() && m_pageItems[newPage]) {
                if (m_pageItems[newPage]->pixmap().isNull()) {
                    QImage pageImage = m_popplerRenderer->renderPage(newPage, m_zoomSelector->zoomFactor());
                    if (!pageImage.isNull()) {
                        QPixmap pixmap = QPixmap::fromImage(pageImage);
                        if (QApplication::primaryScreen()) {
                            pixmap.setDevicePixelRatio(QApplication::primaryScreen()->devicePixelRatio());
                        }
                        m_pageItems[newPage]->setPixmap(pixmap);
                        m_pageItems[newPage]->setVisible(true);
                    }
                }
            }
        } else if (m_currentPageItem) {
            // Smooth fade out
            QGraphicsOpacityEffect *effect = new QGraphicsOpacityEffect();
            m_currentPageItem->setGraphicsEffect(effect);

            QPropertyAnimation *fadeOut = new QPropertyAnimation(effect, "opacity");
            fadeOut->setDuration(100);
            fadeOut->setStartValue(1.0);
            fadeOut->setEndValue(0.5);
            fadeOut->setEasingCurve(QEasingCurve::Linear);
            fadeOut->start(QAbstractAnimation::DeleteWhenStopped);

            QTimer::singleShot(100, this, [this, newPage]() {
                m_currentPage = newPage;

                if (m_navigator) m_navigator->setCurrentPage(newPage);
                if (m_selectionHandler) m_selectionHandler->setCurrentPage(m_currentPage);
                expandAndHighlightChapter(newPage);

                renderPage(newPage);

                // Smooth fade in
                if (m_currentPageItem) {
                    QGraphicsOpacityEffect *effectIn = new QGraphicsOpacityEffect();
                    m_currentPageItem->setGraphicsEffect(effectIn);
                    effectIn->setOpacity(0.0);

                    QPropertyAnimation *fadeIn = new QPropertyAnimation(effectIn, "opacity");
                    fadeIn->setDuration(100);
                    fadeIn->setStartValue(0.5);
                    fadeIn->setEndValue(1.0);
                    fadeIn->setEasingCurve(QEasingCurve::Linear);
                    fadeIn->start(QAbstractAnimation::DeleteWhenStopped);
                }

                // Scroll to TOP of next page
                QTimer::singleShot(50, this, [this]() {
                    scrollToTop();
                });
            });
        } else {
            m_currentPage = newPage;
            if (m_navigator) m_navigator->setCurrentPage(newPage);
            if (m_selectionHandler) m_selectionHandler->setCurrentPage(m_currentPage);

            expandAndHighlightChapter(newPage);
            renderPage(newPage);

            // Scroll to TOP of next page
            QTimer::singleShot(50, this, [this]() {
                scrollToTop();
            });
        }
    }
}

void MainWindow::scrollToTop()
{
    if (ui->graphicsView->verticalScrollBar()) {
        ui->graphicsView->verticalScrollBar()->setValue(0);
    }
}

void MainWindow::on_actionExit_triggered()
{
    close();
}

MainWindow::~MainWindow()
{
    this->blockSignals(true);

    if (m_backgroundCacheTimer) {
        m_backgroundCacheTimer->stop();
        m_backgroundCacheTimer->disconnect();
        m_backgroundCacheTimer->deleteLater();
        m_backgroundCacheTimer = nullptr;
    }

    if (m_preRenderTimer) {
        m_preRenderTimer->stop();
        m_preRenderTimer->disconnect();
    }

    if (m_searchTimer) {
        m_searchTimer->stop();
        m_searchTimer->disconnect();
    }

    disconnect();

    if (ui && ui->graphicsView) {
        if (m_selectionHandler) {
            ui->graphicsView->viewport()->removeEventFilter(m_selectionHandler);
        }
        ui->graphicsView->viewport()->removeEventFilter(this);
    }

    if (m_selectionHandler) {
        m_selectionHandler->clearSelection();
        m_selectionHandler->disconnect();
    }

    if (m_pdfScene) {
        m_pdfScene->blockSignals(true);
        m_pdfScene->clear();
    }

    m_pageItems.clear();
    m_pageCache.clear();
    m_highlightedPages.clear();
    m_currentSearchMatches.clear();

    if (m_popplerDocument) {
        delete m_popplerDocument;
        m_popplerDocument = nullptr;
    }

    if (ui) {
        delete ui;
        ui = nullptr;
    }

    qDebug() << "MainWindow destructor finished";
}

