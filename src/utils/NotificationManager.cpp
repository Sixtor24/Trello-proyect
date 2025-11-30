#include "utils/NotificationManager.h"
#include <QDateTime>

NotificationManager& NotificationManager::instance() {
    static NotificationManager instance;
    return instance;
}

NotificationManager::NotificationManager() : monitoredProject(nullptr) {
    timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, &NotificationManager::checkDueDates);
}

NotificationManager::~NotificationManager() {
    stopMonitoring();
}

void NotificationManager::startMonitoring(Project* project) {
    monitoredProject = project;
    timer->start(60000); // Verificar cada minuto
}

void NotificationManager::stopMonitoring() {
    timer->stop();
    monitoredProject = nullptr;
}

void NotificationManager::checkDueDates() {
    if (!monitoredProject) return;

    QDateTime now = QDateTime::currentDateTime();
    
    for (Board* board : monitoredProject->getAllBoards()) {
        for (Task* task : board->getAllTasks()) {
            if (task->getStatus() == Task::COMPLETED) continue;
            
            QDateTime dueDate = task->getDueDate();
            if (!dueDate.isValid()) continue;

            qint64 hoursUntilDue = now.secsTo(dueDate) / 3600;

            if (hoursUntilDue < 0) {
                emit taskOverdue(task->getTitle());
            } else if (hoursUntilDue <= 24) {
                emit taskDueSoon(task->getTitle(), static_cast<int>(hoursUntilDue));
            }
        }
    }
}

