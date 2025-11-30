#include "models/ActivityLog.h"

ActivityLog::ActivityLog()
    : taskId(""), userId(""), action(CREATED), details(""), 
      timestamp(QDateTime::currentDateTime()) {}

ActivityLog::ActivityLog(const QString& taskId, const QString& userId,
                         ActionType action, const QString& details,
                         const QDateTime& timestamp)
    : taskId(taskId), userId(userId), action(action), 
      details(details), timestamp(timestamp) {}

QString ActivityLog::getActionString() const {
    switch (action) {
        case CREATED: return "Creada";
        case MODIFIED: return "Modificada";
        case MOVED: return "Movida";
        case ASSIGNED: return "Asignada";
        case COMPLETED: return "Completada";
        case DELETED: return "Eliminada";
        default: return "Desconocida";
    }
}

QJsonObject ActivityLog::toJson() const {
    QJsonObject json;
    json["taskId"] = taskId;
    json["userId"] = userId;
    json["action"] = static_cast<int>(action);
    json["details"] = details;
    json["timestamp"] = timestamp.toString(Qt::ISODate);
    return json;
}

ActivityLog ActivityLog::fromJson(const QJsonObject& json) {
    return ActivityLog(
        json["taskId"].toString(),
        json["userId"].toString(),
        static_cast<ActionType>(json["action"].toInt()),
        json["details"].toString(),
        QDateTime::fromString(json["timestamp"].toString(), Qt::ISODate)
    );
}

