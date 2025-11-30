#ifndef BOARD_H
#define BOARD_H

#include <QString>
#include <QList>
#include <QJsonObject>
#include "Task.h"

class Board {
public:
    Board();
    Board(const QString& id, const QString& name);

    QString getId() const { return id; }
    QString getName() const { return name; }
    void setName(const QString& name) { this->name = name; }

    // Gestión de tareas
    void addTask(const Task& task);
    void removeTask(const QString& taskId);
    Task* getTask(const QString& taskId);
    QList<Task*> getTasksByStatus(Task::Status status);
    QList<Task*> getAllTasks();

    // Serialización
    QJsonObject toJson() const;
    static Board fromJson(const QJsonObject& json);

private:
    QString id;
    QString name;
    QList<Task> tasks;
};

#endif // BOARD_H

