#include "views/ActivityLogDialog.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QGroupBox>
#include <QMessageBox>
#include <QListWidget>

ActivityLogDialog::ActivityLogDialog(Project* project, Task* task, QWidget* parent)
    : QDialog(parent), project(project), task(task) {
    setupUI();
    loadActivityLogs();
    if (task) {
        loadTaskHistory();
    }
}

void ActivityLogDialog::setupUI() {
    setWindowTitle("Historial de Actividad");
    setMinimumSize(700, 500);
    
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    
    // Sección de logs de actividad
    QGroupBox* logsGroup = new QGroupBox("Registro de Actividad", this);
    QVBoxLayout* logsLayout = new QVBoxLayout(logsGroup);
    
    QHBoxLayout* filterLayout = new QHBoxLayout();
    QLabel* filterLabel = new QLabel("Filtrar:", this);
    filterCombo = new QComboBox(this);
    filterCombo->addItem("Todas las acciones");
    filterCombo->addItem("Creadas");
    filterCombo->addItem("Modificadas");
    filterCombo->addItem("Movidas");
    filterCombo->addItem("Asignadas");
    filterCombo->addItem("Completadas");
    filterCombo->addItem("Eliminadas");
    connect(filterCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &ActivityLogDialog::filterLogs);
    filterLayout->addWidget(filterLabel);
    filterLayout->addWidget(filterCombo);
    filterLayout->addStretch();
    
    logsLayout->addLayout(filterLayout);
    
    logsList = new QListWidget(this);
    logsLayout->addWidget(logsList);
    
    mainLayout->addWidget(logsGroup);
    
    // Sección de historial de versiones (solo si hay una tarea específica)
    if (task) {
        QGroupBox* historyGroup = new QGroupBox("Historial de Versiones (Patrón Memento)", this);
        QVBoxLayout* historyLayout = new QVBoxLayout(historyGroup);
        
        QLabel* historyLabel = new QLabel("Doble clic para restaurar una versión:", this);
        historyLayout->addWidget(historyLabel);
        
        historyList = new QListWidget(this);
        connect(historyList, &QListWidget::itemDoubleClicked,
                this, &ActivityLogDialog::restoreVersion);
        historyLayout->addWidget(historyList);
        
        mainLayout->addWidget(historyGroup);
    } else {
        historyList = nullptr;
    }
    
    // Botón cerrar
    QHBoxLayout* buttonsLayout = new QHBoxLayout();
    closeButton = new QPushButton("Cerrar", this);
    connect(closeButton, &QPushButton::clicked, this, &QDialog::accept);
    buttonsLayout->addStretch();
    buttonsLayout->addWidget(closeButton);
    
    mainLayout->addLayout(buttonsLayout);
}

void ActivityLogDialog::loadActivityLogs() {
    logsList->clear();
    
    QList<ActivityLog> logs;
    if (task) {
        logs = project->getActivityLogs(task->getId());
    } else {
        logs = project->getActivityLogs();
    }
    
    for (const ActivityLog& log : logs) {
        QString text = QString("[%1] %2: %3")
            .arg(log.getTimestamp().toString("dd/MM/yyyy HH:mm"))
            .arg(log.getActionString())
            .arg(log.getDetails());
        
        QListWidgetItem* item = new QListWidgetItem(text);
        
        // Colorear según el tipo de acción
        switch (log.getAction()) {
            case ActivityLog::CREATED:
                item->setForeground(Qt::darkGreen);
                break;
            case ActivityLog::MODIFIED:
                item->setForeground(Qt::blue);
                break;
            case ActivityLog::MOVED:
                item->setForeground(Qt::darkCyan);
                break;
            case ActivityLog::COMPLETED:
                item->setForeground(Qt::darkMagenta);
                break;
            case ActivityLog::DELETED:
                item->setForeground(Qt::red);
                break;
            default:
                break;
        }
        
        item->setData(Qt::UserRole, static_cast<int>(log.getAction()));
        logsList->addItem(item);
    }
}

void ActivityLogDialog::loadTaskHistory() {
    if (!task || !historyList) return;
    
    historyList->clear();
    
    QList<std::shared_ptr<TaskMemento>> history = task->getHistory();
    
    for (int i = 0; i < history.size(); ++i) {
        const TaskMemento& memento = *history[i];
        QString text = QString("Versión %1 - %2\nTítulo: %3\nDescripción: %4...")
            .arg(i + 1)
            .arg(memento.getTimestamp().toString("dd/MM/yyyy HH:mm"))
            .arg(memento.getTitle())
            .arg(memento.getDescription().left(50));
        
        QListWidgetItem* item = new QListWidgetItem(text);
        item->setData(Qt::UserRole, i);
        historyList->addItem(item);
    }
    
    if (history.isEmpty()) {
        historyList->addItem("No hay historial de versiones disponible");
    }
}

void ActivityLogDialog::filterLogs() {
    int filterIndex = filterCombo->currentIndex();
    
    for (int i = 0; i < logsList->count(); ++i) {
        QListWidgetItem* item = logsList->item(i);
        
        if (filterIndex == 0) {
            item->setHidden(false);
        } else {
            int actionType = item->data(Qt::UserRole).toInt();
            item->setHidden(actionType != (filterIndex - 1));
        }
    }
}

void ActivityLogDialog::restoreVersion(QListWidgetItem* item) {
    if (!task) return;
    
    int versionIndex = item->data(Qt::UserRole).toInt();
    QList<std::shared_ptr<TaskMemento>> history = task->getHistory();
    
    if (versionIndex < 0 || versionIndex >= history.size()) {
        return;
    }
    
    QMessageBox::StandardButton reply = QMessageBox::question(
        this, "Restaurar Versión",
        "¿Está seguro de restaurar esta versión? Los cambios actuales se perderán.",
        QMessageBox::Yes | QMessageBox::No
    );
    
    if (reply == QMessageBox::Yes) {
        task->restoreFromMemento(*history[versionIndex]);
        QMessageBox::information(this, "Éxito", 
            "Versión restaurada. Guarde el proyecto para mantener los cambios.");
        accept();
    }
}

