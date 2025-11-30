#include "views/MainWindow.h"
#include "views/ProjectDialog.h"
#include "utils/DataManager.h"
#include "utils/NotificationManager.h"
#include <QMenuBar>
#include <QMenu>
#include <QMessageBox>
#include <QInputDialog>
#include <QVBoxLayout>
#include <QDockWidget>
#include <QStatusBar>
#include <QApplication>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent), currentProject(nullptr) {
    setupUI();
    setupMenuBar();
    setupToolBar();
    
    // Conectar notificaciones
    connect(&NotificationManager::instance(), &NotificationManager::taskDueSoon,
            this, &MainWindow::onTaskDueSoon);
    connect(&NotificationManager::instance(), &NotificationManager::taskOverdue,
            this, &MainWindow::onTaskOverdue);
    
    resize(1200, 800);
    updateWindowTitle();
}

MainWindow::~MainWindow() {
    closeCurrentProject();
}

void MainWindow::setupUI() {
    // Widget central con tabs mejorados
    tabWidget = new QTabWidget(this);
    tabWidget->setTabsClosable(true);
    tabWidget->setMovable(true);
    
    // Conectar señal de cierre de tab
    connect(tabWidget, &QTabWidget::tabCloseRequested, this, &MainWindow::deleteBoard);
    tabWidget->setStyleSheet(
        "QTabWidget::pane { "
        "   border: none; "
        "   background: #fafbfc; "
        "} "
        "QTabBar { "
        "   qproperty-drawBase: 0; "
        "} "
        "QTabBar::tab { "
        "   background: qlineargradient(x1:0, y1:0, x2:0, y2:1, "
        "       stop:0 #e8eaf6, stop:1 #c5cae9); "
        "   border: none; "
        "   padding: 6px 14px; "
        "   margin-right: 4px; "
        "   margin-top: 3px; "
        "   border-radius: 5px 5px 0 0; "
        "   color: #5e6c84; "
        "   font-weight: 600; "
        "   font-size: 11px; "
        "   min-width: 70px; "
        "   max-width: 150px; "
        "} "
        "QTabBar::tab:hover { "
        "   background: qlineargradient(x1:0, y1:0, x2:0, y2:1, "
        "       stop:0 #c5cae9, stop:1 #9fa8da); "
        "} "
        "QTabBar::tab:selected { "
        "   background: qlineargradient(x1:0, y1:0, x2:0, y2:1, "
        "       stop:0 #667eea, stop:1 #764ba2); "
        "   color: white; "
        "   padding: 7px 14px; "
        "}"
    );
    setCentralWidget(tabWidget);

    // Dock para lista de proyectos con mejor diseño
    QDockWidget* projectsDock = new QDockWidget("Proyectos", this);
    projectsDock->setMinimumWidth(180);
    projectsDock->setMaximumWidth(200);
    projectsDock->setStyleSheet(
        "QDockWidget { "
        "   font-weight: bold; "
        "   font-size: 11px; "
        "   background: #f4f5f7; "
        "} "
        "QDockWidget::title { "
        "   background: qlineargradient(x1:0, y1:0, x2:0, y2:1, "
        "       stop:0 #667eea, stop:1 #764ba2); "
        "   color: white; "
        "   padding: 5px; "
        "   border-radius: 0px; "
        "   text-align: center; "
        "}"
    );
    
    projectsList = new QListWidget(projectsDock);
    projectsList->setStyleSheet(
        "QListWidget { "
        "   background-color: #f4f5f7; "
        "   border: none; "
        "   padding: 5px; "
        "   font-size: 11px; "
        "   outline: none; "
        "} "
        "QListWidget::item { "
        "   background-color: white; "
        "   border: none; "
        "   border-left: 3px solid #667eea; "
        "   border-radius: 4px; "
        "   padding: 8px 6px; "
        "   margin: 2px; "
        "   color: #172b4d; "
        "   outline: none; "
        "} "
        "QListWidget::item:hover { "
        "   background-color: #e4f2ff; "
        "   border-left: 3px solid #764ba2; "
        "} "
        "QListWidget::item:selected { "
        "   background: qlineargradient(x1:0, y1:0, x2:1, y2:0, "
        "       stop:0 #667eea, stop:1 #764ba2); "
        "   color: white; "
        "   border-left: 3px solid white; "
        "   outline: none; "
        "} "
        "QListWidget::item:focus { "
        "   outline: none; "
        "   border: none; "
        "   border-left: 3px solid #667eea; "
        "}"
    );
    projectsDock->setWidget(projectsList);
    addDockWidget(Qt::LeftDockWidgetArea, projectsDock);

    connect(projectsList, &QListWidget::itemClicked,
            this, &MainWindow::switchProject);

    // Barra de estado con mejor estilo
    statusLabel = new QLabel("✨ Listo para trabajar");
    statusLabel->setStyleSheet(
        "QLabel { "
        "   color: #5e6c84; "
        "   font-weight: bold; "
        "   padding: 4px 8px; "
        "}"
    );
    statusBar()->addPermanentWidget(statusLabel);
    statusBar()->setStyleSheet(
        "QStatusBar { "
        "   background: qlineargradient(x1:0, y1:0, x2:0, y2:1, "
        "       stop:0 #f4f5f7, stop:1 #e8eaf6); "
        "   border-top: 1px solid #dfe1e6; "
        "}"
    );

    showProjectsList();
}

void MainWindow::setupMenuBar() {
    QMenuBar* menuBar = new QMenuBar(this);
    setMenuBar(menuBar);

    // Menú Archivo
    QMenu* fileMenu = menuBar->addMenu("&Archivo");
    
    newProjectAction = new QAction("📁 Nuevo Proyecto", this);
    newProjectAction->setShortcut(QKeySequence::New);
    connect(newProjectAction, &QAction::triggered, this, &MainWindow::createNewProject);
    fileMenu->addAction(newProjectAction);

    saveProjectAction = new QAction("💾 Guardar", this);
    saveProjectAction->setShortcut(QKeySequence::Save);
    connect(saveProjectAction, &QAction::triggered, this, &MainWindow::saveCurrentProject);
    fileMenu->addAction(saveProjectAction);

    fileMenu->addSeparator();

    exitAction = new QAction("🚪 Salir", this);
    exitAction->setShortcut(QKeySequence::Quit);
    connect(exitAction, &QAction::triggered, this, &QApplication::quit);
    fileMenu->addAction(exitAction);

    // Menú Tablero
    QMenu* boardMenu = menuBar->addMenu("&Tablero");
    
    newBoardAction = new QAction("➕ Tablero", this);
    connect(newBoardAction, &QAction::triggered, this, &MainWindow::createNewBoard);
    boardMenu->addAction(newBoardAction);
}

void MainWindow::setupToolBar() {
    toolBar = addToolBar("Herramientas");
    toolBar->setMovable(false);
    toolBar->setIconSize(QSize(20, 20));
    toolBar->setToolButtonStyle(Qt::ToolButtonTextBesideIcon);
    
    toolBar->setStyleSheet(
        "QToolBar { "
        "   background: qlineargradient(x1:0, y1:0, x2:0, y2:1, "
        "       stop:0 #ffffff, stop:1 #f4f5f7); "
        "   border-bottom: 2px solid #dfe1e6; "
        "   spacing: 8px; "
        "   padding: 8px; "
        "} "
        "QToolButton { "
        "   background: white; "
        "   border: 1px solid #dfe1e6; "
        "   border-radius: 6px; "
        "   padding: 6px 12px; "
        "   margin: 2px; "
        "   font-size: 13px; "
        "   color: #172b4d; "
        "} "
        "QToolButton:hover { "
        "   background: #e4f2ff; "
        "   border: 1px solid #667eea; "
        "} "
        "QToolButton:pressed { "
        "   background: #d0e7ff; "
        "}"
    );
    
    toolBar->addAction(newProjectAction);
    toolBar->addAction(saveProjectAction);
    toolBar->addSeparator();
    toolBar->addAction(newBoardAction);
    
    // Espaciador para empujar el botón de nueva tarea a la derecha
    QWidget* spacer = new QWidget();
    spacer->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
    toolBar->addWidget(spacer);
    
    // Botón de nueva tarea en el toolbar
    QPushButton* newTaskBtn = new QPushButton("+ Nueva Tarea", this);
    newTaskBtn->setFixedHeight(30);
    newTaskBtn->setCursor(Qt::PointingHandCursor);
    newTaskBtn->setStyleSheet(
        "QPushButton { "
        "   background: qlineargradient(x1:0, y1:0, x2:1, y2:0, "
        "       stop:0 #11998e, stop:1 #38ef7d); "
        "   color: white; "
        "   border: none; "
        "   padding: 6px 16px; "
        "   border-radius: 4px; "
        "   font-weight: bold; "
        "   font-size: 12px; "
        "} "
        "QPushButton:hover { "
        "   background: qlineargradient(x1:0, y1:0, x2:1, y2:0, "
        "       stop:0 #0f8776, stop:1 #2dd969); "
        "} "
        "QPushButton:pressed { "
        "   background: qlineargradient(x1:0, y1:0, x2:1, y2:0, "
        "       stop:0 #0d6f5f, stop:1 #25b555); "
        "}"
    );
    connect(newTaskBtn, &QPushButton::clicked, this, &MainWindow::createNewTaskFromToolbar);
    toolBar->addWidget(newTaskBtn);
}

void MainWindow::createNewProject() {
    ProjectDialog dialog(nullptr, this);
    if (dialog.exec() == QDialog::Accepted) {
        closeCurrentProject();
        currentProject = new Project(dialog.getProject());
        
        // Crear un tablero por defecto
        Board defaultBoard(QUuid::createUuid().toString(), "Tablero Principal");
        currentProject->addBoard(defaultBoard);
        
        // Guardar
        DataManager::instance().saveProject(*currentProject);
        
        // Actualizar UI
        showProjectsList();
        loadProject(currentProject->getId());
        showNotification("Proyecto creado exitosamente");
    }
}


void MainWindow::saveCurrentProject() {
    if (!currentProject) {
        QMessageBox::warning(this, "Guardar", "No hay proyecto abierto");
        return;
    }

    if (DataManager::instance().saveProject(*currentProject)) {
        showNotification("Proyecto guardado exitosamente");
    } else {
        QMessageBox::critical(this, "Error", "No se pudo guardar el proyecto");
    }
}

void MainWindow::createNewBoard() {
    if (!currentProject) {
        QMessageBox::warning(this, "Nuevo Tablero", "Primero debe crear o abrir un proyecto");
        return;
    }

    bool ok;
    QString name = QInputDialog::getText(this, "Nuevo Tablero",
                                         "Nombre del tablero:", QLineEdit::Normal,
                                         "Nuevo Tablero", &ok);
    if (ok && !name.isEmpty()) {
        // Crear tablero nuevo
        Board board(QUuid::createUuid().toString(), name);
        currentProject->addBoard(board);
        
        // Obtener el tablero recién agregado
        Board* newBoard = currentProject->getAllBoards().last();
        
        // Crear vista para el tablero
        BoardView* view = new BoardView(newBoard, currentProject, this);
        connect(view, &BoardView::boardModified, this, &MainWindow::saveCurrentProject);
        
        // Agregar tab
        tabWidget->addTab(view, name);
        boardViews.append(view);
        
        // Guardar el proyecto con el nuevo tablero
        saveCurrentProject();
        
        showNotification(QString("Tablero '%1' creado en proyecto '%2'")
            .arg(name).arg(currentProject->getName()));
    }
}

void MainWindow::showProjectsList() {
    projectsList->clear();
    
    QList<Project> projects = DataManager::instance().loadAllProjects();
    for (const Project& project : projects) {
        QListWidgetItem* item = new QListWidgetItem(project.getName());
        item->setData(Qt::UserRole, project.getId());
        projectsList->addItem(item);
    }
}

void MainWindow::switchProject(QListWidgetItem* item) {
    QString projectId = item->data(Qt::UserRole).toString();
    loadProject(projectId);
}

void MainWindow::loadProject(const QString& projectId) {
    closeCurrentProject();
    
    currentProject = new Project();
    if (!DataManager::instance().loadProject(projectId, *currentProject)) {
        delete currentProject;
        currentProject = nullptr;
        QMessageBox::critical(this, "Error", "No se pudo cargar el proyecto");
        return;
    }

    // Limpiar cualquier tab previo
    boardViews.clear();
    
    // Cargar SOLO los tableros de ESTE proyecto
    QList<Board*> projectBoards = currentProject->getAllBoards();
    
    if (projectBoards.isEmpty()) {
        // Si el proyecto no tiene tableros, mostrar mensaje
        showNotification(QString("Proyecto '%1' cargado - Sin tableros aún")
            .arg(currentProject->getName()));
    } else {
        // Cargar tableros del proyecto
        for (Board* board : projectBoards) {
            BoardView* view = new BoardView(board, currentProject, this);
            connect(view, &BoardView::boardModified, this, &MainWindow::saveCurrentProject);
            
            tabWidget->addTab(view, board->getName());
            boardViews.append(view);
        }
        
        showNotification(QString("Proyecto '%1' cargado - %2 tablero(s)")
            .arg(currentProject->getName()).arg(projectBoards.size()));
    }

    // Iniciar monitoreo de notificaciones
    NotificationManager::instance().startMonitoring(currentProject);

    updateWindowTitle();
}

void MainWindow::closeCurrentProject() {
    if (currentProject) {
        NotificationManager::instance().stopMonitoring();
        
        // Limpiar tabs
        while (tabWidget->count() > 0) {
            tabWidget->removeTab(0);
        }
        
        boardViews.clear();
        delete currentProject;
        currentProject = nullptr;
    }
}

void MainWindow::updateWindowTitle() {
    QString title = "Trello Manager";
    if (currentProject) {
        title += " - " + currentProject->getName();
    }
    setWindowTitle(title);
}

void MainWindow::showNotification(const QString& message) {
    statusLabel->setText(message);
    statusBar()->showMessage(message, 5000);
}

void MainWindow::onTaskDueSoon(const QString& taskTitle, int hoursRemaining) {
    QString msg = QString("La tarea '%1' vence en %2 horas").arg(taskTitle).arg(hoursRemaining);
    QMessageBox::warning(this, "Tarea por vencer", msg);
}

void MainWindow::onTaskOverdue(const QString& taskTitle) {
    QString msg = QString("La tarea '%1' está vencida").arg(taskTitle);
    QMessageBox::critical(this, "Tarea vencida", msg);
}

void MainWindow::createNewTaskFromToolbar() {
    if (!currentProject) {
        QMessageBox::warning(this, "Nueva Tarea", "Primero debe abrir un proyecto");
        return;
    }
    
    // Obtener la vista del tablero actual
    int currentIndex = tabWidget->currentIndex();
    if (currentIndex >= 0 && currentIndex < boardViews.size()) {
        BoardView* currentBoardView = boardViews[currentIndex];
        if (currentBoardView) {
            // Llamar al método createNewTask de BoardView
            QMetaObject::invokeMethod(currentBoardView, "createNewTask");
        }
    }
}

void MainWindow::deleteBoard(int index) {
    if (!currentProject) {
        return;
    }
    
    if (index < 0 || index >= boardViews.size()) {
        return;
    }
    
    // Obtener el tablero del proyecto usando el índice
    QList<Board*> allBoards = currentProject->getAllBoards();
    if (index >= allBoards.size()) {
        return;
    }
    
    Board* boardToDelete = allBoards[index];
    QString boardName = boardToDelete->getName();
    int taskCount = boardToDelete->getAllTasks().size();
    
    // Confirmar eliminación
    QString message = QString("¿Está seguro de eliminar el tablero '%1'?").arg(boardName);
    
    if (taskCount > 0) {
        message += QString("\n\n⚠️ Este tablero contiene %1 tarea(s) que también se eliminarán.").arg(taskCount);
    }
    
    QMessageBox::StandardButton reply = QMessageBox::question(
        this, "Eliminar Tablero",
        message,
        QMessageBox::Yes | QMessageBox::No,
        QMessageBox::No
    );
    
    if (reply == QMessageBox::Yes) {
        // Eliminar el tablero del proyecto
        currentProject->removeBoard(boardToDelete->getId());
        
        // Remover la vista
        BoardView* boardView = boardViews[index];
        tabWidget->removeTab(index);
        boardViews.removeAt(index);
        delete boardView;
        
        // Guardar el proyecto
        saveCurrentProject();
        
        showNotification(QString("Tablero '%1' eliminado").arg(boardName));
    }
}

