#include "models/TaskMemento.h"

TaskMemento::TaskMemento(const QString& taskId, const QString& description,
                         const QString& title, int status, const QDateTime& timestamp)
    : taskId(taskId), description(description), title(title), 
      status(status), timestamp(timestamp) {}

QJsonObject TaskMemento::toJson() const {
    QJsonObject json;
    json["taskId"] = taskId;
    json["description"] = description;
    json["title"] = title;
    json["status"] = status;
    json["timestamp"] = timestamp.toString(Qt::ISODate);
    return json;
}

TaskMemento TaskMemento::fromJson(const QJsonObject& json) {
    return TaskMemento(
        json["taskId"].toString(),
        json["description"].toString(),
        json["title"].toString(),
        json["status"].toInt(),
        QDateTime::fromString(json["timestamp"].toString(), Qt::ISODate)
    );
}

