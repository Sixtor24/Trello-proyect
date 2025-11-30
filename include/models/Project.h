#ifndef PROJECT_H
#define PROJECT_H

#include <QString>
#include <QList>
#include <QJsonObject>
#include "Board.h"
#include "User.h"
#include "ActivityLog.h"

class Project {
public:
    Project();
    Project(const QString& id, const QString& name, const QString& description);

    QString getId() const { return id; }
    QString getName() const { return name; }
    QString getDescription() const { return description; }
    
    void setName(const QString& name) { this->name = name; }
    void setDescription(const QString& description) { this->description = description; }

    // Gestión de tableros
    void addBoard(const Board& board);
    void removeBoard(const QString& boardId);
    Board* getBoard(const QString& boardId);
    QList<Board*> getAllBoards();

    // Gestión de usuarios
    void addUser(const User& user);
    void removeUser(const QString& userId);
    User* getUser(const QString& userId);
    QList<User*> getAllUsers();

    // Gestión de logs de actividad
    void addActivityLog(const ActivityLog& log);
    QList<ActivityLog> getActivityLogs(const QString& taskId = QString()) const;

    // Serialización
    QJsonObject toJson() const;
    static Project fromJson(const QJsonObject& json);

private:
    QString id;
    QString name;
    QString description;
    QList<Board> boards;
    QList<User> users;
    QList<ActivityLog> activityLogs;
};

#endif // PROJECT_H

