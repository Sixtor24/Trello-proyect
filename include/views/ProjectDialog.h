#ifndef PROJECTDIALOG_H
#define PROJECTDIALOG_H

#include <QDialog>
#include <QLineEdit>
#include <QTextEdit>
#include <QPushButton>
#include <QListWidget>
#include "models/Project.h"

class ProjectDialog : public QDialog {
    Q_OBJECT

public:
    explicit ProjectDialog(Project* project = nullptr, QWidget* parent = nullptr);
    Project getProject() const;

private slots:
    void addUser();
    void removeUser();
    void validateAndAccept();

private:
    void setupUI();
    void loadProjectData();

    Project* editingProject;
    bool isEditing;

    QLineEdit* nameEdit;
    QTextEdit* descriptionEdit;
    QListWidget* usersList;
    
    QPushButton* addUserButton;
    QPushButton* removeUserButton;
    QPushButton* saveButton;
    QPushButton* cancelButton;
};

#endif // PROJECTDIALOG_H

