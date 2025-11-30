#include "models/User.h"
#include <QUuid>

User::User() : id(QUuid::createUuid().toString()), name(""), email("") {}

User::User(const QString& id, const QString& name, const QString& email)
    : id(id), name(name), email(email) {}

QJsonObject User::toJson() const {
    QJsonObject json;
    json["id"] = id;
    json["name"] = name;
    json["email"] = email;
    return json;
}

User User::fromJson(const QJsonObject& json) {
    return User(
        json["id"].toString(),
        json["name"].toString(),
        json["email"].toString()
    );
}

