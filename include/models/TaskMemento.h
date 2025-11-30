#ifndef TASK_MEMENTO_H
#define TASK_MEMENTO_H

#include <QString>
#include <QDateTime>
#include <QJsonObject>

// Patrón Memento para mantener el estado de una tarea
class TaskMemento {
public:
    TaskMemento(const QString& taskId, const QString& description, 
                const QString& title, int status, const QDateTime& timestamp);

    QString getTaskId() const { return taskId; }
    QString getDescription() const { return description; }
    QString getTitle() const { return title; }
    int getStatus() const { return status; }
    QDateTime getTimestamp() const { return timestamp; }

    QJsonObject toJson() const;
    static TaskMemento fromJson(const QJsonObject& json);

private:
    QString taskId;
    QString description;
    QString title;
    int status;
    QDateTime timestamp;
};

#endif // TASK_MEMENTO_H

