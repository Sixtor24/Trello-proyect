#include "views/ProjectDialog.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QMessageBox>
#include <QInputDialog>
#include <QUuid>
#include <QGroupBox>

ProjectDialog::ProjectDialog(Project* project, QWidget* parent)
    : QDialog(parent), editingProject(project), isEditing(project != nullptr) {
    setupUI();
    if (isEditing) {
        loadProjectData();
    }
}

void ProjectDialog::setupUI() {
    setWindowTitle(isEditing ? "✏️ Editar Proyecto" : "🚀 Nuevo Proyecto");
    setMinimumWidth(550);
    setMinimumHeight(500);
    
    setStyleSheet(
        "QDialog { "
        "   background: qlineargradient(x1:0, y1:0, x2:0, y2:1, "
        "       stop:0 #fafbfc, stop:1 #f4f5f7); "
        "} "
        "QLabel { "
        "   color: #172b4d; "
        "   font-weight: bold; "
        "   font-size: 12px; "
        "} "
        "QLineEdit, QTextEdit { "
        "   border: 2px solid #dfe1e6; "
        "   border-radius: 6px; "
        "   padding: 8px; "
        "   background: white; "
        "   font-size: 13px; "
        "   color: #172b4d; "
        "} "
        "QLineEdit:focus, QTextEdit:focus { "
        "   border: 2px solid #667eea; "
        "} "
        "QPushButton { "
        "   border: none; "
        "   border-radius: 6px; "
        "   padding: 10px 20px; "
        "   font-weight: bold; "
        "   font-size: 13px; "
        "} "
        "QGroupBox { "
        "   border: 2px solid #dfe1e6; "
        "   border-radius: 8px; "
        "   margin-top: 12px; "
        "   padding-top: 16px; "
        "   font-weight: bold; "
        "   color: #172b4d; "
        "} "
        "QListWidget { "
        "   border: 2px solid #dfe1e6; "
        "   border-radius: 6px; "
        "   background: white; "
        "   color: #172b4d; "
        "} "
        "QListWidget::item { "
        "   padding: 8px; "
        "   border-radius: 4px; "
        "   margin: 2px; "
        "   color: #172b4d; "
        "}"
    );
    
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    
    // Formulario
    QFormLayout* formLayout = new QFormLayout();
    
    nameEdit = new QLineEdit(this);
    nameEdit->setPlaceholderText("Nombre del proyecto");
    formLayout->addRow("Nombre:", nameEdit);
    
    descriptionEdit = new QTextEdit(this);
    descriptionEdit->setPlaceholderText("Descripción del proyecto");
    descriptionEdit->setMaximumHeight(100);
    formLayout->addRow("Descripción:", descriptionEdit);
    
    mainLayout->addLayout(formLayout);
    
    // Sección de usuarios
    QGroupBox* usersGroup = new QGroupBox("Miembros del Equipo", this);
    QVBoxLayout* usersLayout = new QVBoxLayout(usersGroup);
    
    usersList = new QListWidget(this);
    usersList->setMaximumHeight(150);
    usersLayout->addWidget(usersList);
    
    QHBoxLayout* usersButtons = new QHBoxLayout();
    addUserButton = new QPushButton("Agregar Usuario", this);
    removeUserButton = new QPushButton("Eliminar Usuario", this);
    connect(addUserButton, &QPushButton::clicked, this, &ProjectDialog::addUser);
    connect(removeUserButton, &QPushButton::clicked, this, &ProjectDialog::removeUser);
    usersButtons->addWidget(addUserButton);
    usersButtons->addWidget(removeUserButton);
    usersLayout->addLayout(usersButtons);
    
    mainLayout->addWidget(usersGroup);
    
    // Botones de acción con diseño mejorado
    QHBoxLayout* buttonsLayout = new QHBoxLayout();
    saveButton = new QPushButton("💾 Guardar Proyecto", this);
    cancelButton = new QPushButton("❌ Cancelar", this);
    
    saveButton->setMinimumHeight(45);
    cancelButton->setMinimumHeight(45);
    saveButton->setCursor(Qt::PointingHandCursor);
    cancelButton->setCursor(Qt::PointingHandCursor);
    
    saveButton->setStyleSheet(
        "QPushButton { "
        "   background: qlineargradient(x1:0, y1:0, x2:1, y2:0, "
        "       stop:0 #667eea, stop:1 #764ba2); "
        "   color: white; "
        "} "
        "QPushButton:hover { "
        "   background: qlineargradient(x1:0, y1:0, x2:1, y2:0, "
        "       stop:0 #764ba2, stop:1 #667eea); "
        "}"
    );
    
    cancelButton->setStyleSheet(
        "QPushButton { "
        "   background: #e0e0e0; "
        "   color: #5e6c84; "
        "} "
        "QPushButton:hover { "
        "   background: #bdbdbd; "
        "}"
    );
    
    saveButton->setDefault(true);
    connect(saveButton, &QPushButton::clicked, this, &ProjectDialog::validateAndAccept);
    connect(cancelButton, &QPushButton::clicked, this, &QDialog::reject);
    
    buttonsLayout->addStretch();
    buttonsLayout->addWidget(cancelButton);
    buttonsLayout->addWidget(saveButton);
    
    mainLayout->addLayout(buttonsLayout);
}

void ProjectDialog::loadProjectData() {
    if (!editingProject) return;
    
    nameEdit->setText(editingProject->getName());
    descriptionEdit->setPlainText(editingProject->getDescription());
    
    for (User* user : editingProject->getAllUsers()) {
        QListWidgetItem* item = new QListWidgetItem(
            QString("%1 (%2)").arg(user->getName()).arg(user->getEmail())
        );
        item->setData(Qt::UserRole, user->getId());
        usersList->addItem(item);
    }
}

void ProjectDialog::addUser() {
    bool okName, okEmail;
    QString name = QInputDialog::getText(this, "Nuevo Usuario",
                                         "Nombre:", QLineEdit::Normal,
                                         "", &okName);
    if (!okName || name.isEmpty()) return;
    
    QString email = QInputDialog::getText(this, "Nuevo Usuario",
                                          "Email:", QLineEdit::Normal,
                                          "", &okEmail);
    if (!okEmail || email.isEmpty()) return;
    
    QListWidgetItem* item = new QListWidgetItem(
        QString("%1 (%2)").arg(name).arg(email)
    );
    item->setData(Qt::UserRole, QUuid::createUuid().toString());
    item->setData(Qt::UserRole + 1, name);
    item->setData(Qt::UserRole + 2, email);
    usersList->addItem(item);
}

void ProjectDialog::removeUser() {
    QListWidgetItem* item = usersList->currentItem();
    if (item) {
        delete item;
    }
}

void ProjectDialog::validateAndAccept() {
    if (nameEdit->text().trimmed().isEmpty()) {
        QMessageBox::warning(this, "Validación", "El nombre es obligatorio");
        nameEdit->setFocus();
        return;
    }
    
    accept();
}

Project ProjectDialog::getProject() const {
    Project project;
    
    if (isEditing && editingProject) {
        project = *editingProject;
    } else {
        project = Project(QUuid::createUuid().toString(), "", "");
    }
    
    project.setName(nameEdit->text().trimmed());
    project.setDescription(descriptionEdit->toPlainText());
    
    // Si no es edición, agregar usuarios
    if (!isEditing) {
        for (int i = 0; i < usersList->count(); ++i) {
            QListWidgetItem* item = usersList->item(i);
            QString userId = item->data(Qt::UserRole).toString();
            QString name = item->data(Qt::UserRole + 1).toString();
            QString email = item->data(Qt::UserRole + 2).toString();
            
            User user(userId, name, email);
            project.addUser(user);
        }
    }
    
    return project;
}

