#ifndef TASK_H
#define TASK_H

#include <QString>
#include <QDateTime>
#include <QList>
#include <QJsonObject>
#include <memory>
#include "TaskMemento.h"

class Task {
public:
    enum Status {
        PENDING,
        IN_PROGRESS,
        COMPLETED
    };

    Task();
    Task(const QString& id, const QString& title, const QString& description);

    // Getters
    QString getId() const { return id; }
    QString getTitle() const { return title; }
    QString getDescription() const { return description; }
    Status getStatus() const { return status; }
    QString getAssignedUserId() const { return assignedUserId; }
    QDateTime getDueDate() const { return dueDate; }
    QDateTime getCreatedDate() const { return createdDate; }
    QList<QString> getSubtaskIds() const { return subtaskIds; }
    QList<QString> getDependencyIds() const { return dependencyIds; }
    int getPriority() const { return priority; }

    // Setters
    void setTitle(const QString& title);
    void setDescription(const QString& description);
    void setStatus(Status status);
    void setAssignedUserId(const QString& userId) { assignedUserId = userId; }
    void setDueDate(const QDateTime& date) { dueDate = date; }
    void setPriority(int priority) { this->priority = priority; }

    // Subtareas
    void addSubtask(const QString& subtaskId);
    void removeSubtask(const QString& subtaskId);

    // Dependencias
    void addDependency(const QString& taskId);
    void removeDependency(const QString& taskId);
    bool canStart(const QList<Task*>& allTasks) const;

    // Patrón Memento
    std::shared_ptr<TaskMemento> createMemento() const;
    void restoreFromMemento(const TaskMemento& memento);
    QList<std::shared_ptr<TaskMemento>> getHistory() const { return history; }

    // Serialización
    QJsonObject toJson() const;
    static Task fromJson(const QJsonObject& json);

    static QString statusToString(Status status);
    static Status stringToStatus(const QString& str);

private:
    QString id;
    QString title;
    QString description;
    Status status;
    QString assignedUserId;
    QDateTime dueDate;
    QDateTime createdDate;
    QList<QString> subtaskIds;
    QList<QString> dependencyIds;
    int priority; // 1 = Baja, 2 = Media, 3 = Alta
    
    QList<std::shared_ptr<TaskMemento>> history; // Historial de versiones
};

#endif // TASK_H

