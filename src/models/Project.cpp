#include "models/Project.h"
#include <QUuid>
#include <QJsonArray>

Project::Project()
    : id(QUuid::createUuid().toString()), name("Nuevo Proyecto"), description("") {}

Project::Project(const QString& id, const QString& name, const QString& description)
    : id(id), name(name), description(description) {}

void Project::addBoard(const Board& board) {
    boards.append(board);
}

void Project::removeBoard(const QString& boardId) {
    for (int i = 0; i < boards.size(); ++i) {
        if (boards[i].getId() == boardId) {
            boards.removeAt(i);
            break;
        }
    }
}

Board* Project::getBoard(const QString& boardId) {
    for (Board& board : boards) {
        if (board.getId() == boardId) {
            return &board;
        }
    }
    return nullptr;
}

QList<Board*> Project::getAllBoards() {
    QList<Board*> result;
    for (Board& board : boards) {
        result.append(&board);
    }
    return result;
}

void Project::addUser(const User& user) {
    users.append(user);
}

void Project::removeUser(const QString& userId) {
    for (int i = 0; i < users.size(); ++i) {
        if (users[i].getId() == userId) {
            users.removeAt(i);
            break;
        }
    }
}

User* Project::getUser(const QString& userId) {
    for (User& user : users) {
        if (user.getId() == userId) {
            return &user;
        }
    }
    return nullptr;
}

QList<User*> Project::getAllUsers() {
    QList<User*> result;
    for (User& user : users) {
        result.append(&user);
    }
    return result;
}

void Project::addActivityLog(const ActivityLog& log) {
    activityLogs.append(log);
}

QList<ActivityLog> Project::getActivityLogs(const QString& taskId) const {
    if (taskId.isEmpty()) {
        return activityLogs;
    }

    QList<ActivityLog> result;
    for (const ActivityLog& log : activityLogs) {
        if (log.getTaskId() == taskId) {
            result.append(log);
        }
    }
    return result;
}

QJsonObject Project::toJson() const {
    QJsonObject json;
    json["id"] = id;
    json["name"] = name;
    json["description"] = description;

    QJsonArray boardsArray;
    for (const Board& board : boards) {
        boardsArray.append(board.toJson());
    }
    json["boards"] = boardsArray;

    QJsonArray usersArray;
    for (const User& user : users) {
        usersArray.append(user.toJson());
    }
    json["users"] = usersArray;

    QJsonArray logsArray;
    for (const ActivityLog& log : activityLogs) {
        logsArray.append(log.toJson());
    }
    json["activityLogs"] = logsArray;

    return json;
}

Project Project::fromJson(const QJsonObject& json) {
    Project project(json["id"].toString(), json["name"].toString(), json["description"].toString());

    QJsonArray boardsArray = json["boards"].toArray();
    for (const QJsonValue& val : boardsArray) {
        project.boards.append(Board::fromJson(val.toObject()));
    }

    QJsonArray usersArray = json["users"].toArray();
    for (const QJsonValue& val : usersArray) {
        project.users.append(User::fromJson(val.toObject()));
    }

    QJsonArray logsArray = json["activityLogs"].toArray();
    for (const QJsonValue& val : logsArray) {
        project.activityLogs.append(ActivityLog::fromJson(val.toObject()));
    }

    return project;
}

