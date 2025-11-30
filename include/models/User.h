#ifndef USER_H
#define USER_H

#include <QString>
#include <QJsonObject>

class User {
public:
    User();
    User(const QString& id, const QString& name, const QString& email);

    QString getId() const { return id; }
    QString getName() const { return name; }
    QString getEmail() const { return email; }
    
    void setName(const QString& name) { this->name = name; }
    void setEmail(const QString& email) { this->email = email; }

    QJsonObject toJson() const;
    static User fromJson(const QJsonObject& json);

private:
    QString id;
    QString name;
    QString email;
};

#endif // USER_H

