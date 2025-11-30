#include "models/Task.h"
#include <QUuid>
#include <QJsonArray>

Task::Task()
    : id(QUuid::createUuid().toString()), title(""), description(""),
      status(PENDING), assignedUserId(""), priority(2),
      createdDate(QDateTime::currentDateTime()) {}

Task::Task(const QString& id, const QString& title, const QString& description)
    : id(id), title(title), description(description), status(PENDING),
      assignedUserId(""), priority(2), createdDate(QDateTime::currentDateTime()) {}

void Task::setTitle(const QString& title) {
    if (this->title != title) {
        createMemento(); // Guardar estado anterior
        this->title = title;
    }
}

void Task::setDescription(const QString& description) {
    if (this->description != description) {
        createMemento(); // Guardar estado anterior
        this->description = description;
    }
}

void Task::setStatus(Status status) {
    if (this->status != status) {
        createMemento(); // Guardar estado anterior
        this->status = status;
    }
}

void Task::addSubtask(const QString& subtaskId) {
    if (!subtaskIds.contains(subtaskId)) {
        subtaskIds.append(subtaskId);
    }
}

void Task::removeSubtask(const QString& subtaskId) {
    subtaskIds.removeAll(subtaskId);
}

void Task::addDependency(const QString& taskId) {
    if (!dependencyIds.contains(taskId) && taskId != id) {
        dependencyIds.append(taskId);
    }
}

void Task::removeDependency(const QString& taskId) {
    dependencyIds.removeAll(taskId);
}

bool Task::canStart(const QList<Task*>& allTasks) const {
    if (dependencyIds.isEmpty()) {
        return true;
    }

    for (const QString& depId : dependencyIds) {
        for (Task* task : allTasks) {
            if (task->getId() == depId && task->getStatus() != COMPLETED) {
                return false;
            }
        }
    }
    return true;
}

std::shared_ptr<TaskMemento> Task::createMemento() const {
    auto memento = std::make_shared<TaskMemento>(
        id, description, title, static_cast<int>(status), QDateTime::currentDateTime()
    );
    return memento;
}

void Task::restoreFromMemento(const TaskMemento& memento) {
    this->description = memento.getDescription();
    this->title = memento.getTitle();
    this->status = static_cast<Status>(memento.getStatus());
}

QJsonObject Task::toJson() const {
    QJsonObject json;
    json["id"] = id;
    json["title"] = title;
    json["description"] = description;
    json["status"] = static_cast<int>(status);
    json["assignedUserId"] = assignedUserId;
    json["dueDate"] = dueDate.toString(Qt::ISODate);
    json["createdDate"] = createdDate.toString(Qt::ISODate);
    json["priority"] = priority;

    QJsonArray subtasksArray;
    for (const QString& subtaskId : subtaskIds) {
        subtasksArray.append(subtaskId);
    }
    json["subtasks"] = subtasksArray;

    QJsonArray depsArray;
    for (const QString& depId : dependencyIds) {
        depsArray.append(depId);
    }
    json["dependencies"] = depsArray;

    QJsonArray historyArray;
    for (const auto& memento : history) {
        historyArray.append(memento->toJson());
    }
    json["history"] = historyArray;

    return json;
}

Task Task::fromJson(const QJsonObject& json) {
    Task task(json["id"].toString(), json["title"].toString(), json["description"].toString());
    task.status = static_cast<Status>(json["status"].toInt());
    task.assignedUserId = json["assignedUserId"].toString();
    task.dueDate = QDateTime::fromString(json["dueDate"].toString(), Qt::ISODate);
    task.createdDate = QDateTime::fromString(json["createdDate"].toString(), Qt::ISODate);
    task.priority = json["priority"].toInt(2);

    QJsonArray subtasksArray = json["subtasks"].toArray();
    for (const QJsonValue& val : subtasksArray) {
        task.subtaskIds.append(val.toString());
    }

    QJsonArray depsArray = json["dependencies"].toArray();
    for (const QJsonValue& val : depsArray) {
        task.dependencyIds.append(val.toString());
    }

    QJsonArray historyArray = json["history"].toArray();
    for (const QJsonValue& val : historyArray) {
        auto memento = std::make_shared<TaskMemento>(TaskMemento::fromJson(val.toObject()));
        task.history.append(memento);
    }

    return task;
}

QString Task::statusToString(Status status) {
    switch (status) {
        case PENDING: return "Pendiente";
        case IN_PROGRESS: return "En Progreso";
        case COMPLETED: return "Completado";
        default: return "Desconocido";
    }
}

Task::Status Task::stringToStatus(const QString& str) {
    if (str == "Pendiente") return PENDING;
    if (str == "En Progreso") return IN_PROGRESS;
    if (str == "Completado") return COMPLETED;
    return PENDING;
}

