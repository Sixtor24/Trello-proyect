#ifndef ACTIVITYLOGDIALOG_H
#define ACTIVITYLOGDIALOG_H

#include <QDialog>
#include <QListWidget>
#include <QComboBox>
#include <QPushButton>
#include "models/Project.h"
#include "models/Task.h"

class ActivityLogDialog : public QDialog {
    Q_OBJECT

public:
    explicit ActivityLogDialog(Project* project, Task* task = nullptr, QWidget* parent = nullptr);

private slots:
    void filterLogs();
    void restoreVersion(QListWidgetItem* item);

private:
    void setupUI();
    void loadActivityLogs();
    void loadTaskHistory();

    Project* project;
    Task* task;

    QListWidget* logsList;
    QListWidget* historyList;
    QComboBox* filterCombo;
    QPushButton* closeButton;
};

#endif // ACTIVITYLOGDIALOG_H

