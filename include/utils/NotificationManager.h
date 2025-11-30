#ifndef NOTIFICATION_MANAGER_H
#define NOTIFICATION_MANAGER_H

#include <QObject>
#include <QTimer>
#include <QList>
#include "models/Task.h"
#include "models/Project.h"

class NotificationManager : public QObject {
    Q_OBJECT

public:
    static NotificationManager& instance();

    void startMonitoring(Project* project);
    void stopMonitoring();
    void checkDueDates();

signals:
    void taskDueSoon(const QString& taskTitle, int hoursRemaining);
    void taskOverdue(const QString& taskTitle);

private:
    NotificationManager();
    ~NotificationManager();
    NotificationManager(const NotificationManager&) = delete;
    NotificationManager& operator=(const NotificationManager&) = delete;

    QTimer* timer;
    Project* monitoredProject;
};

#endif // NOTIFICATION_MANAGER_H

