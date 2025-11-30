#ifndef TASKDIALOG_H
#define TASKDIALOG_H

#include <QDialog>
#include <QLineEdit>
#include <QTextEdit>
#include <QComboBox>
#include <QDateTimeEdit>
#include <QPushButton>
#include <QListWidget>
#include "models/Task.h"
#include "models/Project.h"

class TaskDialog : public QDialog {
    Q_OBJECT

public:
    explicit TaskDialog(Project* project, Board* board, Task* task = nullptr, QWidget* parent = nullptr);
    Task getTask() const;

private slots:
    void addSubtask();
    void removeSubtask();
    void addDependency();
    void removeDependency();
    void validateAndAccept();
    void deleteTask();

private:
    void setupUI();
    void loadTaskData();

    Project* project;
    Board* board;
    Task* editingTask;
    bool isEditing;

    QLineEdit* titleEdit;
    QTextEdit* descriptionEdit;
    QComboBox* statusCombo;
    QComboBox* userCombo;
    QComboBox* priorityCombo;
    QDateTimeEdit* dueDateEdit;
    
    QListWidget* subtasksList;
    QPushButton* addSubtaskButton;
    QPushButton* removeSubtaskButton;
    
    QListWidget* dependenciesList;
    QPushButton* addDependencyButton;
    QPushButton* removeDependencyButton;
    
    QPushButton* saveButton;
    QPushButton* cancelButton;
    QPushButton* deleteButton;
};

#endif // TASKDIALOG_H

