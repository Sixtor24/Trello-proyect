#include "models/Board.h"
#include <QUuid>
#include <QJsonArray>

Board::Board() : id(QUuid::createUuid().toString()), name("Nuevo Tablero") {}

Board::Board(const QString& id, const QString& name) : id(id), name(name) {}

void Board::addTask(const Task& task) {
    tasks.append(task);
}

void Board::removeTask(const QString& taskId) {
    for (int i = 0; i < tasks.size(); ++i) {
        if (tasks[i].getId() == taskId) {
            tasks.removeAt(i);
            break;
        }
    }
}

Task* Board::getTask(const QString& taskId) {
    for (Task& task : tasks) {
        if (task.getId() == taskId) {
            return &task;
        }
    }
    return nullptr;
}

QList<Task*> Board::getTasksByStatus(Task::Status status) {
    QList<Task*> result;
    for (Task& task : tasks) {
        if (task.getStatus() == status) {
            result.append(&task);
        }
    }
    return result;
}

QList<Task*> Board::getAllTasks() {
    QList<Task*> result;
    for (Task& task : tasks) {
        result.append(&task);
    }
    return result;
}

QJsonObject Board::toJson() const {
    QJsonObject json;
    json["id"] = id;
    json["name"] = name;

    QJsonArray tasksArray;
    for (const Task& task : tasks) {
        tasksArray.append(task.toJson());
    }
    json["tasks"] = tasksArray;

    return json;
}

Board Board::fromJson(const QJsonObject& json) {
    Board board(json["id"].toString(), json["name"].toString());

    QJsonArray tasksArray = json["tasks"].toArray();
    for (const QJsonValue& val : tasksArray) {
        board.tasks.append(Task::fromJson(val.toObject()));
    }

    return board;
}

