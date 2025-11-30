#ifndef BOARDVIEW_H
#define BOARDVIEW_H

#include <QWidget>
#include <QListWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QLabel>
#include "models/Board.h"
#include "models/Project.h"

class BoardView : public QWidget {
    Q_OBJECT

public:
    explicit BoardView(Board* board, Project* project, QWidget* parent = nullptr);
    void refresh();

signals:
    void boardModified();

private slots:
    void createNewTask();
    void editTask(QListWidgetItem* item);
    void deleteTask();
    void moveTaskToPending();
    void moveTaskToInProgress();
    void moveTaskToCompleted();
    void showTaskMenu(const QPoint& pos);
    void viewTaskHistory();
    void handleDragDrop(QListWidget* targetList, Task::Status newStatus);

private:
    void setupUI();
    void populateTaskLists();
    Task* getTaskFromItem(QListWidgetItem* item);
    void moveTask(Task* task, Task::Status newStatus);

    Board* board;
    Project* project;

    QListWidget* pendingList;
    QListWidget* inProgressList;
    QListWidget* completedList;
};

#endif // BOARDVIEW_H

