#ifndef ACTIVITY_LOG_H
#define ACTIVITY_LOG_H

#include <QString>
#include <QDateTime>
#include <QJsonObject>

class ActivityLog {
public:
    enum ActionType {
        CREATED,
        MODIFIED,
        MOVED,
        ASSIGNED,
        COMPLETED,
        DELETED
    };

    ActivityLog();
    ActivityLog(const QString& taskId, const QString& userId, 
                ActionType action, const QString& details, 
                const QDateTime& timestamp = QDateTime::currentDateTime());

    QString getTaskId() const { return taskId; }
    QString getUserId() const { return userId; }
    ActionType getAction() const { return action; }
    QString getDetails() const { return details; }
    QDateTime getTimestamp() const { return timestamp; }

    QString getActionString() const;

    QJsonObject toJson() const;
    static ActivityLog fromJson(const QJsonObject& json);

private:
    QString taskId;
    QString userId;
    ActionType action;
    QString details;
    QDateTime timestamp;
};

#endif // ACTIVITY_LOG_H

