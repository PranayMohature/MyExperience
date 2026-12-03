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
#include <QGraphicsPixmapItem>

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow),
    m_zoomSelector(new ZoomSelector(this)),
    m_pageSelector(new QPdfPageSelector(this)),
    m_searchModel(new QPdfSearchModel(this)),
    m_searchField(new QLineEdit(this)),
    m_document(new QPdfDocument(this)),
    m_pdfView(new QPdfView(this)),
    m_manualMenu(new QMenu(this)),
    m_manualLoader(new Loadermanual(m_manualMenu,this)),
    m_handlechapter(new ChapterHandler(m_pdfView,this)),
    m_selectedManual(new SelectedManual(this,this)),
    m_handleDocument(new HandleDocument(this,m_document,this)),
    m_jsonGenerate(new ManualJsonGenerator(this)),
    m_displayManual(new DisplayManual(m_document, this)),
    m_handleSearch(new HandleSearch(m_pdfView,m_searchModel,this)),
    m_navigator(new Navigator(m_pdfView, m_document, this)),
    m_selectionHandler(new PdfSelectionHandler(m_pdfView, m_document, this)),
    m_popplerRenderer(new PopplerRenderer(this)),
    m_pdfScene(new QGraphicsScene(this)),
    m_currentPageItem(nullptr)
{
    ui->setupUi(this);

    // Set up PDF view
    ui->graphicsView->setScene(m_pdfScene);
    ui->graphicsView->setRenderHints(QPainter::Antialiasing | QPainter::SmoothPixmapTransform | QPainter::TextAntialiasing);
    ui->graphicsView->setAlignment(Qt::AlignCenter);

    // QScrollArea *scrollArea = new QScrollArea(this);
    // scrollArea->setWidget(m_pdfView);
    // scrollArea->setWidgetResizable(true);
    // setCentralWidget(scrollArea);

    // m_pdfView->setDocument(m_document);
    // m_pdfView->setPageMode(QPdfView::PageMode::MultiPage);
    // m_pdfView->setSearchModel(m_searchModel);
    // m_pdfView->setFocusPolicy(Qt::StrongFocus);
    // m_pdfView->viewport()->installEventFilter(this);


    setupUiComponents();            //set up components
    setupConnections();             //setup connections
    loadManuals("eng");

}

void MainWindow::setupUiComponents()
{
    // Set up zoom selector
    m_zoomSelector->setFixedWidth(100);
    ui->toolBar->insertWidget(ui->actionZoom_In, m_zoomSelector);
    connect(m_zoomSelector, &ZoomSelector::zoomModeChanged, m_pdfView, &QPdfView::setZoomMode);
    connect(m_zoomSelector, &ZoomSelector::zoomFactorChanged, m_pdfView, &QPdfView::setZoomFactor);
    m_zoomSelector->setZoomFactor(m_pdfView->zoomFactor());
    m_zoomSelector->setZoomMode(m_pdfView->zoomMode());

    // Set up page selector
    ui->toolBar->insertWidget(ui->actionNext, m_pageSelector);
    m_pageSelector->setDocument(m_document);

    // Set up bookmark model
    QPdfBookmarkModel *bookmarkModel = new QPdfBookmarkModel(this);
    bookmarkModel->setDocument(m_document);
    ui->tocTreeView->setModel(bookmarkModel);
    ui->tocTreeView->setHeaderHidden(true);

    // Set up search field
    ui->tocTreeView->setItemDelegate(new SearchResultDelegate(this));
    ui->toolBar->insertWidget(ui->actionSearch, m_searchField);
    m_searchField->setPlaceholderText(tr("Search..."));
    m_searchField->setMaximumWidth(200);
    m_searchModel->setDocument(m_document);
    m_searchField->setClearButtonEnabled(true);

    m_searchProgressBar = new QProgressBar(this);
    m_searchProgressBar->setRange(0, 100);
    m_searchProgressBar->setTextVisible(true);
    m_searchProgressBar->setFormat("Searching %p%");
    m_searchProgressBar->setFixedWidth(400);
    m_searchProgressBar->setVisible(false);

    m_searchStatusLabel = new QLabel(this);
    m_searchStatusLabel->setVisible(false);

    ui->statusBar->addPermanentWidget(m_searchStatusLabel);
    ui->statusBar->addPermanentWidget(m_searchProgressBar);

    // Add language selection dropdown
    QComboBox *languageComboBox = new QComboBox(this);
    QString configPath = QDir(QCoreApplication::applicationDirPath()).filePath("config.json");
    QFile configFile(configPath);
    if (configFile.open(QIODevice::ReadOnly)) {
        QJsonDocument configDoc = QJsonDocument::fromJson(configFile.readAll());
        if (!configDoc.isNull()) {
            QJsonArray langSupport = configDoc.object()["lang_support"].toArray();
            for (const QJsonValue &langVal : std::as_const(langSupport)) {
                QJsonObject langObj = langVal.toObject();
                QString langCode = langObj["lang"].toString();
                QString displayName = langObj["display"].toString();

                languageComboBox->addItem(displayName, langCode);
                m_langMap[languageComboBox->count() - 1] = langCode;
            }
        }
    }
    //fallback if config.json not exist
    if (languageComboBox->count() == 0) {
        languageComboBox->addItem("English", "eng");
        languageComboBox->addItem("Chinese", "cht");
        m_langMap[0] = "eng";
        m_langMap[1] = "cht";
    }
    ui->toolBar->addWidget(languageComboBox);

    connect(languageComboBox, QOverload<int>::of(&QComboBox::currentIndexChanged),
        [this, languageComboBox](int index) {
            QString language = languageComboBox->itemData(index).toString();
            loadManuals(language);
        });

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
        if (page == m_pdfView->pageNavigator()->currentPage()) {
            m_pdfScene->clear();
            m_currentPageItem = m_pdfScene->addPixmap(QPixmap::fromImage(image));
            centerPdfView();
        }
        m_pageCache[page] = image;
    });

    connect(m_handleSearch, &HandleSearch::searchStarted, this, [this]() {
        m_searchProgressBar->setValue(0);
        m_searchStatusLabel->setText(tr("Searching..."));
        m_searchProgressBar->setVisible(true);
        m_searchStatusLabel->setVisible(true);
    });

    connect(m_handleSearch, &HandleSearch::searchProgress, this, [this](int progress, int visibleResults) {
        m_searchProgressBar->setValue(progress);
        m_searchStatusLabel->setText(tr("Found %1 matches (%2%)")
                                         .arg(visibleResults)
                                         .arg(progress));
    });

    connect(m_handleSearch, &HandleSearch::searchCompleted, this, [this](int totalResults) {
        m_searchProgressBar->setValue(100);
        m_searchStatusLabel->setText(tr("%1 results found").arg(totalResults));
        QTimer::singleShot(3000, this, [this]() {
            m_searchProgressBar->setVisible(false);
            m_searchStatusLabel->setVisible(false);
        });
    });

    connect(m_handleSearch, &HandleSearch::searchMatchFound, this, [this](int page, const QPointF &location) {
        if (m_pdfView->pageNavigator()) {
            m_pdfView->pageNavigator()->jump(page, location);
        }
    });


    connect(m_pageSelector, &QPdfPageSelector::currentPageChanged, this, [this](int page) {
        m_navigator->jumpToPage(page);
    });

    connect(m_searchField, &QLineEdit::textEdited, this, [this]() {
        m_handleSearch->performSearch(m_searchField->text());
    });

    connect(m_searchField, &QLineEdit::returnPressed, this, [this]() {
        m_handleSearch->performSearch(m_searchField->text());
    });

    connect(m_searchModel, &QPdfSearchModel::searchStringChanged, this, [this]() {
        QString searchString = m_searchModel->searchString();
        if (searchString.isEmpty()) {
            QPdfBookmarkModel *bookmarkModel = qobject_cast<QPdfBookmarkModel*>(ui->tocTreeView->model());
            if (!bookmarkModel) {
                bookmarkModel = new QPdfBookmarkModel(this);
                bookmarkModel->setDocument(m_document);
            }
            ui->tocTreeView->setModel(bookmarkModel);
            statusBar()->clearMessage();
        }
        else {
            ui->tocTreeView->setModel(m_searchModel);
        }
    });

    connect(m_displayManual, &DisplayManual::navigateToChapter,[this](const QString& chapter) {
                m_searchField->setText(chapter);
                m_searchModel->setSearchString(chapter);
    });

    connect(m_displayManual, &DisplayManual::navigateToPage,[this](int page) {
                pageSelected(page);
            });

    //zoom-in = zoom-out = fill-width
    connect(ui->actionZoom_In, &QAction::triggered, this, [this]() {
        m_pdfView->setZoomFactor(m_pdfView->zoomFactor() * 1.2);
        renderPage(m_pdfView->pageNavigator()->currentPage());
    });

    connect(ui->actionZoom_Out, &QAction::triggered, this, [this]() {
        m_pdfView->setZoomFactor(m_pdfView->zoomFactor() / 1.2);
        renderPage(m_pdfView->pageNavigator()->currentPage());
    });

    connect(ui->actionFit_to_Width, &QAction::triggered, this, [this]() {
        m_pdfView->setZoomMode(QPdfView::ZoomMode::FitToWidth);
        renderPage(m_pdfView->pageNavigator()->currentPage());
    });

    // connect(ui->actionZoom_In, &QAction::triggered, this, [this]() {
    //     m_pdfView->setZoomFactor(m_pdfView->zoomFactor() * 1.2);
    // });

    // connect(ui->actionZoom_Out, &QAction::triggered, this, [this]() {
    //     m_pdfView->setZoomFactor(m_pdfView->zoomFactor() / 1.2);
    // });

    // connect(ui->actionFit_to_Width, &QAction::triggered, this, [this]() {
    //     m_pdfView->setZoomMode(QPdfView::ZoomMode::FitToWidth);
    //     statusBar()->showMessage(tr("Showing the best Preview of page"), 2000);
    // });

    connect(ui->actionSearch, &QAction::triggered, this, [this]() {
        m_searchField->setFocus();
        m_searchField->selectAll();
    });

    connect(m_pdfView, &QPdfView::zoomModeChanged, m_zoomSelector, &ZoomSelector::setZoomMode);
    connect(m_pdfView, &QPdfView::zoomFactorChanged, m_zoomSelector, &ZoomSelector::setZoomFactor);
    connect(ui->tocTreeView, &QAbstractItemView::clicked, this, [this](const QModelIndex &current) {
        if (m_searchField->text().isEmpty()) {
            bookmarkSelected(current);
        } else {
            m_handleSearch->Call_handleSearchResultSelection(current);
        }
    });
    connect(m_manualMenu, &QMenu::triggered, m_selectedManual, &SelectedManual::handleManualSelection);
    connect(m_selectedManual, &SelectedManual::manualSelected, this, &MainWindow::open);
    connect(ui->actionExit, &QAction::triggered, this, &MainWindow::on_actionExit_triggered);
    connect(ui->actionCopy, &QAction::triggered, m_selectionHandler, &PdfSelectionHandler::copySelectedText);
    connect(m_pdfView->pageNavigator(), &QPdfPageNavigator::currentPageChanged, this, [this](int page) {
        renderPage(page);
        m_pageSelector->setCurrentPage(page);
    });

    // Page navigation with arrow keys
    new QShortcut(Qt::Key_Left, this, [this]() {
        on_actionPrevious_triggered();
    });
    new QShortcut(Qt::Key_Right, this, [this]() {
        on_actionNext_triggered();
    });
}

void MainWindow::renderPage(int pageNumber)
{
    if (!m_popplerRenderer->isDocumentLoaded()) return;

    // Check cache first
    if (m_pageCache.contains(pageNumber)) {
        m_pdfScene->clear();
        m_currentPageItem = m_pdfScene->addPixmap(QPixmap::fromImage(m_pageCache[pageNumber]));
        centerPdfView();
        return;
    }

    // Render with current zoom factor
    QImage pageImage = m_popplerRenderer->renderPage(
        pageNumber,
        m_pdfView->zoomFactor()
        );

    if (!pageImage.isNull()) {
        m_pdfScene->clear();
        m_currentPageItem = m_pdfScene->addPixmap(QPixmap::fromImage(pageImage));
        centerPdfView();
        m_pageCache[pageNumber] = pageImage;
    }
}

void MainWindow::centerPdfView()
{
    if (m_currentPageItem) {
        ui->graphicsView->centerOn(m_currentPageItem);
        if (m_pdfView->zoomMode() == QPdfView::ZoomMode::FitToWidth) {
            ui->graphicsView->fitInView(m_currentPageItem, Qt::KeepAspectRatio);
        }
    }
}

void MainWindow::resizeEvent(QResizeEvent *event)
{
    QMainWindow::resizeEvent(event);
    centerPdfView();
}


void MainWindow::generateManualsJson()
{
    if(m_jsonGenerate){
        m_jsonGenerate->Call_generateManualsJson();
    }
}

void MainWindow::pageSelected(int page)
{
    m_navigator->jumpToPage(page);
    setWindowTitle(m_currentManualName);
}

void MainWindow::searchResultSelected(const QModelIndex &current)
{
    if (m_searchField->text().isEmpty()) {
        bookmarkSelected(current);
    }
    else {
        if(m_handleSearch){
            m_handleSearch->Call_handleSearchResultSelection(current);
        }
    }
}

void MainWindow::bookmarkSelected(const QModelIndex &index)
{
    QPdfBookmarkModel *model = qobject_cast<QPdfBookmarkModel*>(ui->tocTreeView->model());
    if (model) {
        QString chapterTitle = model->data(index, Qt::DisplayRole).toString();
        setWindowTitle(tr("%1 - %2").arg(m_currentManualName, chapterTitle));
        m_handlechapter->Call_chapterSelector(index);
    }
}

void MainWindow::open(const QUrl &docLocation)
{
    QString filePath = docLocation.toLocalFile();
    m_pageCache.clear();
    if (m_handleDocument->Call_openDocument(docLocation) &&
        m_popplerRenderer->loadDocument(filePath))
    {
        QFileInfo fileInfo(filePath);
        m_currentManualName = fileInfo.baseName();
        m_currentManualPath = filePath;
        if (m_handleSearch) {
            m_handleSearch->setCurrentManualPath(m_currentManualPath);
        }
        if (m_selectionHandler) {
            m_selectionHandler->setCurrentManualPath(m_currentManualPath);
        }

        renderPage(0);
        setWindowTitle(m_currentManualName);
        QList<QToolButton*> buttons = ui->toolBar->findChildren<QToolButton*>();
        for (QToolButton *button : buttons) {
            if (button->defaultAction() == ui->actiondropdown) {
                button->setText(m_currentManualName);
                break;
            }
        }

        m_pageSelector->setCurrentPage(0);
        m_navigator->jumpToPage(0);
    }
    else
    {
        QMessageBox::warning(this, tr("Error"), tr("Could not load PDF document"));
    }
}


// void MainWindow::open(const QUrl &docLocation)
// {
//     if(m_handleDocument->Call_openDocument(docLocation)){
//         QFileInfo fileInfo(docLocation.toLocalFile());
//         m_currentManualName = fileInfo.baseName();
//         m_currentManualPath = docLocation.toLocalFile();
//         if (m_handleSearch) {
//             m_handleSearch->setCurrentManualPath(m_currentManualPath);
//         }
//         if (m_selectionHandler) {
//             m_selectionHandler->setCurrentManualPath(m_currentManualPath);
//         }

//         setWindowTitle(m_currentManualName);
//         QList<QToolButton*> buttons = ui->toolBar->findChildren<QToolButton*>();
//         for (QToolButton *button : std::as_const(buttons)) {
//             if (button->defaultAction() == ui->actiondropdown) {
//                 button->setText(m_currentManualName);
//                 break;
//             }
//         }
//         pageSelected(0);
//         m_navigator->jumpToPage(0);
//     }
// }

void MainWindow::loadManuals(const QString &language)
{
    QString jsonPath = m_customJsonPath.isEmpty()
    ? QCoreApplication::applicationDirPath() + "/manuals.json"
    : m_customJsonPath;

    if (!QFile::exists(jsonPath)) {
        statusBar()->showMessage(tr("Manuals JSON not found"), 2000);
        return;
    }

    int currentBookId = -1;
    if (!m_currentManualPath.isEmpty()) {
        QFile file(jsonPath);
        if (file.open(QIODevice::ReadOnly)) {
            QJsonDocument doc = QJsonDocument::fromJson(file.readAll());
            QJsonArray manuals = doc.object()["manual_list"].toArray();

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
        QFile file(jsonPath);
        if (file.open(QIODevice::ReadOnly)) {
            QJsonDocument doc = QJsonDocument::fromJson(file.readAll());
            QJsonArray manuals = doc.object()["manual_list"].toArray();

            for (const QJsonValue &value : std::as_const(manuals)) {
                QJsonObject manual = value.toObject();
                if (manual["language"].toString() == language &&
                    manual["bookid"].toInt() == currentBookId) {
                    QString fullPath = QDir(QCoreApplication::applicationDirPath())
                    .absoluteFilePath(manual["path"].toString());
                    open(QUrl::fromLocalFile(fullPath));
                    return;
                }
            }
        }
    }
}

void MainWindow::jumpToChapterByIndex(int chapterIndex)
{
    QPdfBookmarkModel *bookmarkModel = qobject_cast<QPdfBookmarkModel*>(ui->tocTreeView->model());
    m_handlechapter->jumpToChapterByIndex(chapterIndex, bookmarkModel);

    QModelIndexList chapters;
    for (int i = 0; i < bookmarkModel->rowCount(); ++i) {
        chapters.append(bookmarkModel->index(i, 0));
    }

    if (chapterIndex >= 0 && chapterIndex < chapters.size()) {
        QModelIndex targetIndex = chapters[chapterIndex];
        QString chapterTitle = bookmarkModel->data(targetIndex, Qt::DisplayRole).toString();
        setWindowTitle(tr("%1 - %2").arg(m_currentManualName, chapterTitle));
        bookmarkSelected(targetIndex);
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
    m_manuals = doc.object()["manual_list"].toArray();
    QComboBox *languageCombo = findChild<QComboBox*>();
    QString currentLang = languageCombo ? languageCombo->currentData().toString() : "eng";
    m_manualLoader->loadFromJson(jsonPath, currentLang);

    statusBar()->showMessage(tr("Loaded %1 manuals from %2")
                                 .arg(m_manuals.size())
                                 .arg(QFileInfo(jsonPath).fileName()),
                             2000);
}

void MainWindow::handleCommandLineArguments(const QString &language, int bookId, int chapterIndex,int pageIndex)
{
    QFile file("manuals.json");
    if (!file.open(QIODevice::ReadOnly)) {
        QMessageBox::warning(this, tr("Error"), tr("Could not open manuals.json"));
        return;
    }

    QJsonDocument doc = QJsonDocument::fromJson(file.readAll());
    QJsonObject root = doc.object();
    QJsonArray manuals = root["manual_list"].toArray();

    for (const QJsonValue &value : std::as_const(manuals)) {
        QJsonObject manual = value.toObject();
        if (manual["language"].toString() == language &&
            manual["bookid"].toInt() == bookId) {

            QString fullPath = QDir(QCoreApplication::applicationDirPath())
            .absoluteFilePath(manual["path"].toString());
            open(QUrl::fromLocalFile(fullPath));

            QString manualName = manual["manual_name"].toString();
            QJsonArray chapters = manual["chapters"].toArray();

            if (chapterIndex >= 0) {
                QTimer::singleShot(500, this, [this, chapterIndex, manualName]() {
                    setWindowTitle(tr("%1 - Chapter %2").arg(manualName).arg(chapterIndex));
                    jumpToChapterByIndex(chapterIndex);
                });
            }
            else if (pageIndex >= 0) {
                QTimer::singleShot(500, this, [this, pageIndex, manualName, chapters]() {
                    for (const QJsonValue &chapterValue : chapters) {
                        QJsonObject chapter = chapterValue.toObject();
                        if (chapter["index"].toInt() == pageIndex) {
                            int targetPage = chapter["page"].toInt();
                            QString title = chapter["title"].toString();
                            setWindowTitle(tr("%1 - %2 (Page %3)")
                                               .arg(manualName, title)
                                               .arg(targetPage));
                            m_navigator->jumpToPage(targetPage-1);
                            break;
                        }
                    }
                });
            }
            break;
        }
    }
}


//all_actions_performed

bool MainWindow::eventFilter(QObject *obj, QEvent *event)
{
    if (obj == m_pdfView->viewport() && event->type() == QEvent::Wheel) {
        QWheelEvent *wheelEvent = static_cast<QWheelEvent*>(event);
        if (wheelEvent->modifiers() & Qt::ControlModifier) {
            QCoreApplication::sendEvent(this, wheelEvent);
            return true;
        }
    }
    return QMainWindow::eventFilter(obj, event);
}

void MainWindow::wheelEvent(QWheelEvent *event)
{
    if (event->modifiers() & Qt::ControlModifier) {
        const QPoint angleDelta = event->angleDelta();
        if (!angleDelta.isNull() && angleDelta.y() != 0) {
            const double zoomFactor = m_pdfView->zoomFactor();

            if (angleDelta.y() > 0) {
                m_pdfView->setZoomFactor(qMin(zoomFactor * 1.1, 3.0));
            } else {
                m_pdfView->setZoomFactor(qMax(zoomFactor / 1.1, 0.1));
            }
            event->accept();
            return;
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
    if (!m_navigator->previousPage()) {
        statusBar()->showMessage(tr("Already at first page"), 2000);
    }
}

void MainWindow::on_actionNext_triggered()
{
    if (!m_navigator->nextPage()) {
        statusBar()->showMessage(tr("Already at last page"), 2000);
    }
}

void MainWindow::on_actionExit_triggered()
{
    QApplication::quit();
}

MainWindow::~MainWindow()
{
    if (m_popplerRenderer) {
        m_popplerRenderer->closeDocument();
    }
    delete ui;
}
