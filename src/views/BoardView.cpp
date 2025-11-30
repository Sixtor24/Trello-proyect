#include "views/BoardView.h"
#include "views/TaskDialog.h"
#include "views/ActivityLogDialog.h"
#include "models/ActivityLog.h"
#include <QGroupBox>
#include <QMenu>
#include <QMessageBox>
#include <QFont>
#include <QApplication>
#include <QAbstractItemModel>
#include <QTimer>

BoardView::BoardView(Board* board, Project* project, QWidget* parent)
    : QWidget(parent), board(board), project(project) {
    setupUI();
    populateTaskLists();
}

void BoardView::setupUI() {
    QHBoxLayout* mainLayout = new QHBoxLayout(this);
    mainLayout->setSpacing(20);
    mainLayout->setContentsMargins(15, 15, 15, 15);
    
    // Crear tres columnas para el tablero Kanban
    QStringList columnTitles = {"📋 Pendiente", "⚡ En Progreso", "✅ Completado"};
    QStringList columnColors = {"#ebecf0", "#e3f2fd", "#e8f5e9"};
    QStringList headerColors = {"#5e6c84", "#1976d2", "#2e7d32"};
    QList<QListWidget*> lists = {nullptr, nullptr, nullptr};
    
    for (int i = 0; i < 3; ++i) {
        QGroupBox* groupBox = new QGroupBox(columnTitles[i], this);
        groupBox->setStyleSheet(
            QString("QGroupBox { "
            "   background-color: %1; "
            "   border: none; "
            "   border-radius: 12px; "
            "   font-weight: bold; "
            "   font-size: 14px; "
            "   color: %2; "
            "   padding: 15px; "
            "   margin-top: 12px; "
            "} "
            "QGroupBox::title { "
            "   subcontrol-origin: margin; "
            "   left: 12px; "
            "   padding: 5px 10px; "
            "}").arg(columnColors[i]).arg(headerColors[i])
        );
        
        QVBoxLayout* columnLayout = new QVBoxLayout(groupBox);
        columnLayout->setContentsMargins(8, 25, 8, 8);
        
        QListWidget* listWidget = new QListWidget(groupBox);
        listWidget->setSelectionMode(QAbstractItemView::SingleSelection);
        listWidget->setContextMenuPolicy(Qt::CustomContextMenu);
        listWidget->setDragDropMode(QAbstractItemView::DragDrop);
        listWidget->setDefaultDropAction(Qt::MoveAction);
        listWidget->setAcceptDrops(true);
        listWidget->setDragEnabled(true);
        listWidget->setStyleSheet(
            QString("QListWidget { "
            "   background-color: transparent; "
            "   border: none; "
            "   padding: 5px; "
            "   outline: none; "
            "} "
            "QListWidget::item { "
            "   background: qlineargradient(x1:0, y1:0, x2:0, y2:1, "
            "       stop:0 #ffffff, stop:1 #f8f9fa); "
            "   border: none; "
            "   border-left: 4px solid %1; "
            "   border-radius: 8px; "
            "   padding: 15px; "
            "   margin: 6px; "
            "   box-shadow: 0 2px 4px rgba(0,0,0,0.1); "
            "} "
            "QListWidget::item:hover { "
            "   background: qlineargradient(x1:0, y1:0, x2:0, y2:1, "
            "       stop:0 %2, stop:1 %3); "
            "   border-left: 5px solid %1; "
            "   transform: translateY(-2px); "
            "} "
            "QListWidget::item:selected { "
            "   background: qlineargradient(x1:0, y1:0, x2:0, y2:1, "
            "       stop:0 %1, stop:1 %4); "
            "   color: white; "
            "   border-left: 5px solid white; "
            "   font-weight: bold; "
            "}").arg(headerColors[i])
                   .arg(i == 0 ? "#f0f4ff" : (i == 1 ? "#e3f2fd" : "#e8f5e9"))
                   .arg(i == 0 ? "#e8eeff" : (i == 1 ? "#bbdefb" : "#c8e6c9"))
                   .arg(i == 0 ? "#3f51b5" : (i == 1 ? "#1565c0" : "#1b5e20"))
        );
        
        connect(listWidget, &QListWidget::itemDoubleClicked,
                this, &BoardView::editTask);
        connect(listWidget, &QListWidget::customContextMenuRequested,
                this, &BoardView::showTaskMenu);
        
        // Conectar evento de drop para actualizar estado
        listWidget->setProperty("columnIndex", i);
        connect(listWidget->model(), &QAbstractItemModel::rowsInserted,
                this, [this, listWidget, i](const QModelIndex &parent, int first, int last) {
                    Q_UNUSED(parent);
                    Q_UNUSED(first);
                    Q_UNUSED(last);
                    QTimer::singleShot(100, this, [this, listWidget, i]() {
                        handleDragDrop(listWidget, static_cast<Task::Status>(i));
                    });
                });
        
        columnLayout->addWidget(listWidget);
        mainLayout->addWidget(groupBox);
        lists[i] = listWidget;
    }
    
    pendingList = lists[0];
    inProgressList = lists[1];
    completedList = lists[2];
    
    // Layout principal más limpio
    setLayout(mainLayout);
    
    // Establecer color de fondo del widget principal
    setStyleSheet("QWidget { background-color: #fafbfc; }");
}

void BoardView::populateTaskLists() {
    pendingList->clear();
    inProgressList->clear();
    completedList->clear();
    
    QList<Task*> tasks = board->getAllTasks();
    for (Task* task : tasks) {
        QListWidget* targetList = nullptr;
        
        switch (task->getStatus()) {
            case Task::PENDING:
                targetList = pendingList;
                break;
            case Task::IN_PROGRESS:
                targetList = inProgressList;
                break;
            case Task::COMPLETED:
                targetList = completedList;
                break;
        }
        
        if (targetList) {
            QString itemText = task->getTitle();
            
            // Agregar indicador de prioridad con más estilo
            QString priorityIcon = "";
            if (task->getPriority() == 3) priorityIcon = " 🔴";
            else if (task->getPriority() == 2) priorityIcon = " 🟡";
            else priorityIcon = " 🟢";
            
            itemText += priorityIcon;
            
            // Agregar indicador de fecha de vencimiento
            if (task->getDueDate().isValid()) {
                int daysUntilDue = QDateTime::currentDateTime().daysTo(task->getDueDate());
                if (daysUntilDue < 0) {
                    itemText += " ⚠️ VENCIDA";
                } else if (daysUntilDue <= 1) {
                    itemText += " ⏰ Urgente";
                } else if (daysUntilDue <= 3) {
                    itemText += " 📅 Próxima";
                }
            }
            
            // Agregar indicador de subtareas con estilo
            if (!task->getSubtaskIds().isEmpty()) {
                int totalSubtasks = task->getSubtaskIds().size();
                itemText += QString(" 📋 %1/%1")
                    .arg(totalSubtasks);
            }
            
            // Agregar indicador de usuario asignado
            if (!task->getAssignedUserId().isEmpty()) {
                User* user = project->getUser(task->getAssignedUserId());
                if (user) {
                    itemText += QString("\n👤 %1").arg(user->getName());
                }
            }
            
            QListWidgetItem* item = new QListWidgetItem(itemText);
            item->setData(Qt::UserRole, task->getId());
            
            QFont font;
            font.setPointSize(12);
            font.setWeight(QFont::Medium);
            item->setFont(font);
            
            // Agregar tooltip con más información
            QString tooltip = QString("📝 %1\n\n📄 %2")
                .arg(task->getTitle())
                .arg(task->getDescription().isEmpty() ? "Sin descripción" : task->getDescription());
            
            if (task->getDueDate().isValid()) {
                tooltip += QString("\n\n⏰ Vence: %1")
                    .arg(task->getDueDate().toString("dd/MM/yyyy HH:mm"));
            }
            
            if (!task->getDependencyIds().isEmpty()) {
                tooltip += QString("\n\n🔗 Tiene %1 dependencia%2")
                    .arg(task->getDependencyIds().size())
                    .arg(task->getDependencyIds().size() > 1 ? "s" : "");
            }
            
            item->setToolTip(tooltip);
            
            targetList->addItem(item);
        }
    }
}

void BoardView::createNewTask() {
    TaskDialog dialog(project, board, nullptr, this);
    if (dialog.exec() == QDialog::Accepted) {
        Task newTask = dialog.getTask();
        board->addTask(newTask);
        
        // Registrar actividad
        ActivityLog log(newTask.getId(), "system", ActivityLog::CREATED,
                       "Tarea creada: " + newTask.getTitle());
        project->addActivityLog(log);
        
        refresh();
        emit boardModified();
    }
}

void BoardView::editTask(QListWidgetItem* item) {
    Task* task = getTaskFromItem(item);
    if (!task) return;
    
    TaskDialog dialog(project, board, task, this);
    int result = dialog.exec();
    
    if (result == QDialog::Accepted) {
        Task updatedTask = dialog.getTask();
        *task = updatedTask;
        
        // Registrar actividad
        ActivityLog log(task->getId(), "system", ActivityLog::MODIFIED,
                       "Tarea modificada: " + task->getTitle());
        project->addActivityLog(log);
        
        refresh();
        emit boardModified();
    } else if (result == 2) {
        // Código 2 = eliminar
        // Registrar actividad antes de eliminar
        ActivityLog log(task->getId(), "system", ActivityLog::DELETED,
                       "Tarea eliminada: " + task->getTitle());
        project->addActivityLog(log);
        
        board->removeTask(task->getId());
        refresh();
        emit boardModified();
    }
}

void BoardView::deleteTask() {
    QListWidget* activeList = qobject_cast<QListWidget*>(QApplication::focusWidget());
    if (!activeList) return;
    
    QListWidgetItem* item = activeList->currentItem();
    if (!item) return;
    
    Task* task = getTaskFromItem(item);
    if (!task) return;
    
    QMessageBox::StandardButton reply = QMessageBox::question(
        this, "Eliminar Tarea",
        QString("¿Está seguro de eliminar la tarea '%1'?").arg(task->getTitle()),
        QMessageBox::Yes | QMessageBox::No
    );
    
    if (reply == QMessageBox::Yes) {
        // Registrar actividad
        ActivityLog log(task->getId(), "system", ActivityLog::DELETED,
                       "Tarea eliminada: " + task->getTitle());
        project->addActivityLog(log);
        
        board->removeTask(task->getId());
        refresh();
        emit boardModified();
    }
}

void BoardView::moveTaskToPending() {
    QListWidget* activeList = qobject_cast<QListWidget*>(QApplication::focusWidget());
    if (!activeList) return;
    
    QListWidgetItem* item = activeList->currentItem();
    if (!item) return;
    
    Task* task = getTaskFromItem(item);
    if (task) {
        moveTask(task, Task::PENDING);
    }
}

void BoardView::moveTaskToInProgress() {
    QListWidget* activeList = qobject_cast<QListWidget*>(QApplication::focusWidget());
    if (!activeList) return;
    
    QListWidgetItem* item = activeList->currentItem();
    if (!item) return;
    
    Task* task = getTaskFromItem(item);
    if (task) {
        // Verificar dependencias
        if (!task->canStart(board->getAllTasks())) {
            QMessageBox::warning(this, "Dependencias",
                "Esta tarea no puede comenzar porque depende de otras tareas que no están completadas.");
            return;
        }
        moveTask(task, Task::IN_PROGRESS);
    }
}

void BoardView::moveTaskToCompleted() {
    QListWidget* activeList = qobject_cast<QListWidget*>(QApplication::focusWidget());
    if (!activeList) return;
    
    QListWidgetItem* item = activeList->currentItem();
    if (!item) return;
    
    Task* task = getTaskFromItem(item);
    if (task) {
        moveTask(task, Task::COMPLETED);
    }
}

void BoardView::moveTask(Task* task, Task::Status newStatus) {
    if (!task) return;
    
    Task::Status oldStatus = task->getStatus();
    task->setStatus(newStatus);
    
    // Registrar actividad
    ActivityLog log(task->getId(), "system", ActivityLog::MOVED,
                   QString("Tarea movida de '%1' a '%2'")
                   .arg(Task::statusToString(oldStatus))
                   .arg(Task::statusToString(newStatus)));
    project->addActivityLog(log);
    
    refresh();
    emit boardModified();
}

void BoardView::showTaskMenu(const QPoint& pos) {
    QListWidget* listWidget = qobject_cast<QListWidget*>(sender());
    if (!listWidget) return;
    
    QListWidgetItem* item = listWidget->itemAt(pos);
    if (!item) return;
    
    QMenu menu(this);
    
    QAction* editAction = menu.addAction("Editar");
    QAction* deleteAction = menu.addAction("Eliminar");
    menu.addSeparator();
    QAction* moveToPendingAction = menu.addAction("Mover a Pendiente");
    QAction* moveToProgressAction = menu.addAction("Mover a En Progreso");
    QAction* moveToCompletedAction = menu.addAction("Mover a Completado");
    menu.addSeparator();
    QAction* historyAction = menu.addAction("Ver Historial");
    
    connect(editAction, &QAction::triggered, [this, item]() { editTask(item); });
    connect(deleteAction, &QAction::triggered, this, &BoardView::deleteTask);
    connect(moveToPendingAction, &QAction::triggered, this, &BoardView::moveTaskToPending);
    connect(moveToProgressAction, &QAction::triggered, this, &BoardView::moveTaskToInProgress);
    connect(moveToCompletedAction, &QAction::triggered, this, &BoardView::moveTaskToCompleted);
    connect(historyAction, &QAction::triggered, this, &BoardView::viewTaskHistory);
    
    menu.exec(listWidget->mapToGlobal(pos));
}

void BoardView::viewTaskHistory() {
    QListWidget* activeList = qobject_cast<QListWidget*>(QApplication::focusWidget());
    if (!activeList) return;
    
    QListWidgetItem* item = activeList->currentItem();
    if (!item) return;
    
    Task* task = getTaskFromItem(item);
    if (task) {
        ActivityLogDialog dialog(project, task, this);
        dialog.exec();
    }
}

Task* BoardView::getTaskFromItem(QListWidgetItem* item) {
    if (!item) return nullptr;
    QString taskId = item->data(Qt::UserRole).toString();
    return board->getTask(taskId);
}

void BoardView::refresh() {
    populateTaskLists();
}

void BoardView::handleDragDrop(QListWidget* targetList, Task::Status newStatus) {
    if (targetList->count() == 0) return;
    
    // Buscar la tarea que fue movida revisando todas las tareas
    for (int i = 0; i < targetList->count(); ++i) {
        QListWidgetItem* item = targetList->item(i);
        if (!item) continue;
        
        Task* task = getTaskFromItem(item);
        if (!task) continue;
        
        // Verificar si el estado actual de la tarea no coincide con la columna
        if (task->getStatus() != newStatus) {
            // Verificar dependencias si va a En Progreso
            if (newStatus == Task::IN_PROGRESS && !task->canStart(board->getAllTasks())) {
                QMessageBox::warning(this, "Dependencias",
                    "Esta tarea no puede comenzar porque depende de otras tareas que no están completadas.");
                refresh(); // Revertir el cambio visual
                return;
            }
            
            // Actualizar estado
            Task::Status oldStatus = task->getStatus();
            task->setStatus(newStatus);
            
            // Registrar actividad
            ActivityLog log(task->getId(), "system", ActivityLog::MOVED,
                           QString("Tarea arrastrada de '%1' a '%2'")
                           .arg(Task::statusToString(oldStatus))
                           .arg(Task::statusToString(newStatus)));
            project->addActivityLog(log);
            
            // Refrescar y guardar
            refresh();
            emit boardModified();
            return;
        }
    }
}

