#include "views/TaskDialog.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QLabel>
#include <QMessageBox>
#include <QInputDialog>
#include <QUuid>
#include <QGroupBox>

TaskDialog::TaskDialog(Project* project, Board* board, Task* task, QWidget* parent)
    : QDialog(parent), project(project), board(board), editingTask(task), 
      isEditing(task != nullptr) {
    setupUI();
    if (isEditing) {
        loadTaskData();
    }
}

void TaskDialog::setupUI() {
    setWindowTitle(isEditing ? "✏️ Editar Tarea" : "✨ Nueva Tarea");
    setMinimumWidth(650);
    setMinimumHeight(600);
    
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
        "QLineEdit, QTextEdit, QDateTimeEdit { "
        "   border: 2px solid #dfe1e6; "
        "   border-radius: 6px; "
        "   padding: 8px; "
        "   background: white; "
        "   font-size: 13px; "
        "   color: #172b4d; "
        "} "
        "QLineEdit:focus, QTextEdit:focus, QDateTimeEdit:focus { "
        "   border: 2px solid #667eea; "
        "} "
        "QComboBox { "
        "   border: 2px solid #dfe1e6; "
        "   border-radius: 6px; "
        "   padding: 8px; "
        "   background: white; "
        "   font-size: 13px; "
        "   color: #172b4d; "
        "   min-height: 20px; "
        "} "
        "QComboBox:focus { "
        "   border: 2px solid #667eea; "
        "} "
        "QComboBox::drop-down { "
        "   border: none; "
        "   width: 30px; "
        "} "
        "QComboBox::down-arrow { "
        "   width: 12px; "
        "   height: 12px; "
        "} "
        "QComboBox QAbstractItemView { "
        "   background: white; "
        "   border: 2px solid #667eea; "
        "   border-radius: 6px; "
        "   selection-background-color: #e4f2ff; "
        "   selection-color: #172b4d; "
        "   color: #172b4d; "
        "   padding: 4px; "
        "} "
        "QComboBox QAbstractItemView::item { "
        "   min-height: 30px; "
        "   padding: 6px; "
        "   color: #172b4d; "
        "} "
        "QComboBox QAbstractItemView::item:hover { "
        "   background: #e4f2ff; "
        "   color: #172b4d; "
        "} "
        "QComboBox QAbstractItemView::item:selected { "
        "   background: #667eea; "
        "   color: white; "
        "} "
        "QCalendarWidget QWidget { "
        "   background: white; "
        "   color: #172b4d; "
        "} "
        "QCalendarWidget QAbstractItemView { "
        "   background: white; "
        "   color: #172b4d; "
        "   selection-background-color: #667eea; "
        "   selection-color: white; "
        "} "
        "QCalendarWidget QAbstractItemView:enabled { "
        "   color: #172b4d; "
        "} "
        "QCalendarWidget QMenu { "
        "   background: white; "
        "   color: #172b4d; "
        "} "
        "QCalendarWidget QSpinBox { "
        "   background: white; "
        "   color: #172b4d; "
        "} "
        "QCalendarWidget QToolButton { "
        "   background: white; "
        "   color: #172b4d; "
        "} "
        "QCalendarWidget QToolButton:hover { "
        "   background: #e4f2ff; "
        "   color: #172b4d; "
        "} "
        "QCalendarWidget QTableView { "
        "   background: white; "
        "   color: #172b4d; "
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
        "QGroupBox::title { "
        "   subcontrol-origin: margin; "
        "   left: 12px; "
        "   padding: 4px 8px; "
        "   background: white; "
        "}"
    );
    
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    
    // Formulario principal
    QFormLayout* formLayout = new QFormLayout();
    
    titleEdit = new QLineEdit(this);
    titleEdit->setPlaceholderText("Ingrese el título de la tarea");
    formLayout->addRow("Título:", titleEdit);
    
    descriptionEdit = new QTextEdit(this);
    descriptionEdit->setPlaceholderText("Descripción detallada de la tarea");
    descriptionEdit->setMaximumHeight(100);
    formLayout->addRow("Descripción:", descriptionEdit);
    
    statusCombo = new QComboBox(this);
    statusCombo->addItem("Pendiente", Task::PENDING);
    statusCombo->addItem("En Progreso", Task::IN_PROGRESS);
    statusCombo->addItem("Completado", Task::COMPLETED);
    formLayout->addRow("Estado:", statusCombo);
    
    priorityCombo = new QComboBox(this);
    priorityCombo->addItem("🟢 Baja", 1);
    priorityCombo->addItem("🟡 Media", 2);
    priorityCombo->addItem("🔴 Alta", 3);
    priorityCombo->setCurrentIndex(1);
    formLayout->addRow("Prioridad:", priorityCombo);
    
    userCombo = new QComboBox(this);
    userCombo->addItem("Sin asignar", "");
    for (User* user : project->getAllUsers()) {
        userCombo->addItem(user->getName(), user->getId());
    }
    formLayout->addRow("Asignar a:", userCombo);
    
    dueDateEdit = new QDateTimeEdit(QDateTime::currentDateTime().addDays(7), this);
    dueDateEdit->setCalendarPopup(true);
    dueDateEdit->setDisplayFormat("dd/MM/yyyy HH:mm");
    formLayout->addRow("Fecha de vencimiento:", dueDateEdit);
    
    mainLayout->addLayout(formLayout);
    
    // Sección de subtareas
    QGroupBox* subtasksGroup = new QGroupBox("Subtareas (checklist)", this);
    QVBoxLayout* subtasksLayout = new QVBoxLayout(subtasksGroup);
    
    QLabel* subtasksInfo = new QLabel("Las subtareas son items dentro de esta tarea", this);
    subtasksInfo->setStyleSheet("color: #5e6c84; font-size: 10px; font-weight: normal;");
    subtasksLayout->addWidget(subtasksInfo);
    
    subtasksList = new QListWidget(this);
    subtasksList->setMaximumHeight(100);
    subtasksList->setStyleSheet(
        "QListWidget { "
        "   background: white; "
        "   border: 2px solid #dfe1e6; "
        "   border-radius: 6px; "
        "   padding: 5px; "
        "} "
        "QListWidget::item { "
        "   color: #172b4d; "
        "   padding: 6px; "
        "   border-radius: 4px; "
        "   margin: 2px; "
        "   min-height: 24px; "
        "} "
        "QListWidget::item:hover { "
        "   background: #f4f5f7; "
        "} "
        "QListWidget::indicator { "
        "   width: 20px; "
        "   height: 20px; "
        "   border: 2px solid #667eea; "
        "   border-radius: 4px; "
        "   background: white; "
        "   margin-right: 8px; "
        "} "
        "QListWidget::indicator:unchecked { "
        "   background: white; "
        "   border: 2px solid #667eea; "
        "} "
        "QListWidget::indicator:checked { "
        "   background: #667eea; "
        "   border: 2px solid #667eea; "
        "}"
    );
    subtasksLayout->addWidget(subtasksList);
    
    QHBoxLayout* subtasksButtons = new QHBoxLayout();
    addSubtaskButton = new QPushButton("Agregar", this);
    removeSubtaskButton = new QPushButton("Eliminar", this);
    connect(addSubtaskButton, &QPushButton::clicked, this, &TaskDialog::addSubtask);
    connect(removeSubtaskButton, &QPushButton::clicked, this, &TaskDialog::removeSubtask);
    subtasksButtons->addWidget(addSubtaskButton);
    subtasksButtons->addWidget(removeSubtaskButton);
    subtasksLayout->addLayout(subtasksButtons);
    
    mainLayout->addWidget(subtasksGroup);
    
    // Sección de dependencias
    QGroupBox* dependenciesGroup = new QGroupBox("Dependencias", this);
    QVBoxLayout* dependenciesLayout = new QVBoxLayout(dependenciesGroup);
    
    QLabel* depLabel = new QLabel("Esta tarea depende de:", this);
    dependenciesLayout->addWidget(depLabel);
    
    dependenciesList = new QListWidget(this);
    dependenciesList->setMaximumHeight(100);
    dependenciesLayout->addWidget(dependenciesList);
    
    QHBoxLayout* dependenciesButtons = new QHBoxLayout();
    addDependencyButton = new QPushButton("Agregar", this);
    removeDependencyButton = new QPushButton("Eliminar", this);
    connect(addDependencyButton, &QPushButton::clicked, this, &TaskDialog::addDependency);
    connect(removeDependencyButton, &QPushButton::clicked, this, &TaskDialog::removeDependency);
    dependenciesButtons->addWidget(addDependencyButton);
    dependenciesButtons->addWidget(removeDependencyButton);
    dependenciesLayout->addLayout(dependenciesButtons);
    
    mainLayout->addWidget(dependenciesGroup);
    
    // Botones de acción con mejor diseño
    QHBoxLayout* buttonsLayout = new QHBoxLayout();
    
    deleteButton = new QPushButton("🗑️ Eliminar", this);
    saveButton = new QPushButton("💾 Guardar", this);
    cancelButton = new QPushButton("❌ Cancelar", this);
    
    deleteButton->setMinimumHeight(40);
    saveButton->setMinimumHeight(40);
    cancelButton->setMinimumHeight(40);
    
    deleteButton->setCursor(Qt::PointingHandCursor);
    saveButton->setCursor(Qt::PointingHandCursor);
    cancelButton->setCursor(Qt::PointingHandCursor);
    
    deleteButton->setStyleSheet(
        "QPushButton { "
        "   background: qlineargradient(x1:0, y1:0, x2:1, y2:0, "
        "       stop:0 #eb3349, stop:1 #f45c43); "
        "   color: white; "
        "} "
        "QPushButton:hover { "
        "   background: qlineargradient(x1:0, y1:0, x2:1, y2:0, "
        "       stop:0 #d62839, stop:1 #e04b3a); "
        "}"
    );
    
    saveButton->setStyleSheet(
        "QPushButton { "
        "   background: qlineargradient(x1:0, y1:0, x2:1, y2:0, "
        "       stop:0 #11998e, stop:1 #38ef7d); "
        "   color: white; "
        "} "
        "QPushButton:hover { "
        "   background: qlineargradient(x1:0, y1:0, x2:1, y2:0, "
        "       stop:0 #0f8776, stop:1 #2dd969); "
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
    connect(deleteButton, &QPushButton::clicked, this, &TaskDialog::deleteTask);
    connect(saveButton, &QPushButton::clicked, this, &TaskDialog::validateAndAccept);
    connect(cancelButton, &QPushButton::clicked, this, &QDialog::reject);
    
    // Solo mostrar botón eliminar si es edición
    if (!isEditing) {
        deleteButton->setVisible(false);
    }
    
    buttonsLayout->addWidget(deleteButton);
    buttonsLayout->addStretch();
    buttonsLayout->addWidget(cancelButton);
    buttonsLayout->addWidget(saveButton);
    
    mainLayout->addLayout(buttonsLayout);
}

void TaskDialog::loadTaskData() {
    if (!editingTask) return;
    
    titleEdit->setText(editingTask->getTitle());
    descriptionEdit->setPlainText(editingTask->getDescription());
    
    // Establecer estado
    for (int i = 0; i < statusCombo->count(); ++i) {
        if (statusCombo->itemData(i).toInt() == editingTask->getStatus()) {
            statusCombo->setCurrentIndex(i);
            break;
        }
    }
    
    // Establecer prioridad
    priorityCombo->setCurrentIndex(editingTask->getPriority() - 1);
    
    // Establecer usuario asignado
    for (int i = 0; i < userCombo->count(); ++i) {
        if (userCombo->itemData(i).toString() == editingTask->getAssignedUserId()) {
            userCombo->setCurrentIndex(i);
            break;
        }
    }
    
    // Establecer fecha de vencimiento
    if (editingTask->getDueDate().isValid()) {
        dueDateEdit->setDateTime(editingTask->getDueDate());
    }
    
    // Cargar subtareas como texto simple
    for (const QString& subtaskId : editingTask->getSubtaskIds()) {
        // Los subtaskIds ahora son simplemente texto
        QListWidgetItem* item = new QListWidgetItem(subtaskId);
        item->setData(Qt::UserRole, subtaskId);
        item->setFlags(Qt::ItemIsEnabled | Qt::ItemIsUserCheckable | Qt::ItemIsSelectable);
        item->setCheckState(Qt::Unchecked);
        subtasksList->addItem(item);
    }
    
    // Cargar dependencias
    for (const QString& depId : editingTask->getDependencyIds()) {
        Task* depTask = board->getTask(depId);
        if (depTask) {
            QListWidgetItem* item = new QListWidgetItem(depTask->getTitle());
            item->setData(Qt::UserRole, depId);
            dependenciesList->addItem(item);
        }
    }
}

void TaskDialog::addSubtask() {
    bool ok;
    QString title = QInputDialog::getText(this, "Nueva Subtarea",
                                          "Título de la subtarea:", QLineEdit::Normal,
                                          "", &ok);
    if (ok && !title.isEmpty()) {
        // Solo agregar el texto a la lista, NO crear una tarea separada
        QListWidgetItem* item = new QListWidgetItem(title);
        item->setData(Qt::UserRole, title); // Guardar solo el texto
        item->setFlags(Qt::ItemIsEnabled | Qt::ItemIsUserCheckable | Qt::ItemIsSelectable);
        item->setCheckState(Qt::Unchecked); // Hacer checkeable
        subtasksList->addItem(item);
    }
}

void TaskDialog::removeSubtask() {
    QListWidgetItem* item = subtasksList->currentItem();
    if (item) {
        delete item;
    }
}

void TaskDialog::addDependency() {
    QStringList taskTitles;
    QStringList taskIds;
    
    for (Task* task : board->getAllTasks()) {
        if (!editingTask || task->getId() != editingTask->getId()) {
            taskTitles << task->getTitle();
            taskIds << task->getId();
        }
    }
    
    if (taskTitles.isEmpty()) {
        QMessageBox::information(this, "Sin tareas", "No hay otras tareas disponibles");
        return;
    }
    
    bool ok;
    QString selected = QInputDialog::getItem(this, "Agregar Dependencia",
                                             "Seleccione una tarea:", taskTitles,
                                             0, false, &ok);
    if (ok && !selected.isEmpty()) {
        int index = taskTitles.indexOf(selected);
        if (index >= 0) {
            QString taskId = taskIds[index];
            
            // Verificar que no exista ya
            for (int i = 0; i < dependenciesList->count(); ++i) {
                if (dependenciesList->item(i)->data(Qt::UserRole).toString() == taskId) {
                    QMessageBox::warning(this, "Duplicado", "Esta dependencia ya existe");
                    return;
                }
            }
            
            QListWidgetItem* item = new QListWidgetItem(selected);
            item->setData(Qt::UserRole, taskId);
            dependenciesList->addItem(item);
        }
    }
}

void TaskDialog::removeDependency() {
    QListWidgetItem* item = dependenciesList->currentItem();
    if (item) {
        delete item;
    }
}

void TaskDialog::validateAndAccept() {
    if (titleEdit->text().trimmed().isEmpty()) {
        QMessageBox::warning(this, "Validación", "El título es obligatorio");
        titleEdit->setFocus();
        return;
    }
    
    accept();
}

void TaskDialog::deleteTask() {
    if (!isEditing || !editingTask) {
        return;
    }
    
    QMessageBox::StandardButton reply = QMessageBox::question(
        this, "Eliminar Tarea",
        QString("¿Está seguro de eliminar la tarea '%1'?\n\nEsta acción no se puede deshacer.")
            .arg(editingTask->getTitle()),
        QMessageBox::Yes | QMessageBox::No,
        QMessageBox::No
    );
    
    if (reply == QMessageBox::Yes) {
        // Marcar para eliminación (usaremos el código de resultado)
        done(2); // 2 = eliminar
    }
}

Task TaskDialog::getTask() const {
    Task task;
    
    if (isEditing && editingTask) {
        task = *editingTask;
    } else {
        task = Task(QUuid::createUuid().toString(), "", "");
    }
    
    task.setTitle(titleEdit->text().trimmed());
    task.setDescription(descriptionEdit->toPlainText());
    task.setStatus(static_cast<Task::Status>(statusCombo->currentData().toInt()));
    task.setAssignedUserId(userCombo->currentData().toString());
    task.setDueDate(dueDateEdit->dateTime());
    task.setPriority(priorityCombo->currentData().toInt());
    
    // Actualizar subtareas (ahora son solo texto, no IDs de tareas)
    // Limpiar subtareas existentes y agregar las actuales
    QList<QString> currentSubtasks = task.getSubtaskIds();
    for (const QString& subtaskId : currentSubtasks) {
        task.removeSubtask(subtaskId);
    }
    
    for (int i = 0; i < subtasksList->count(); ++i) {
        QString subtaskText = subtasksList->item(i)->data(Qt::UserRole).toString();
        task.addSubtask(subtaskText);
    }
    
    // Solo actualizar dependencias si es nueva tarea
    if (!isEditing) {
        for (int i = 0; i < dependenciesList->count(); ++i) {
            QString depId = dependenciesList->item(i)->data(Qt::UserRole).toString();
            task.addDependency(depId);
        }
    }
    
    return task;
}

