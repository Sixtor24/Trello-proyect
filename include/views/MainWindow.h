#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTabWidget>
#include <QListWidget>
#include <QToolBar>
#include <QAction>
#include <QLabel>
#include "models/Project.h"
#include "views/BoardView.h"

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow();

private slots:
    void createNewProject();
    void saveCurrentProject();
    void createNewBoard();
    void deleteBoard(int index);
    void showProjectsList();
    void switchProject(QListWidgetItem* item);
    void showNotification(const QString& message);
    void onTaskDueSoon(const QString& taskTitle, int hoursRemaining);
    void onTaskOverdue(const QString& taskTitle);
    void createNewTaskFromToolbar();

private:
    void setupUI();
    void setupMenuBar();
    void setupToolBar();
    void loadProject(const QString& projectId);
    void updateWindowTitle();
    void closeCurrentProject();

    QTabWidget* tabWidget;
    QListWidget* projectsList;
    QToolBar* toolBar;
    QLabel* statusLabel;

    Project* currentProject;
    QList<BoardView*> boardViews;

    QAction* newProjectAction;
    QAction* saveProjectAction;
    QAction* newBoardAction;
    QAction* exitAction;
};

#endif // MAINWINDOW_H

