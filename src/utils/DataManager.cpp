#include "utils/DataManager.h"
#include <QFile>
#include <QDir>
#include <QJsonDocument>
#include <QStandardPaths>
#include <QDebug>

DataManager& DataManager::instance() {
    static DataManager instance;
    return instance;
}

DataManager::DataManager() {
    dataPath = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation) + "/TrelloManager";
    ensureDataDirectoryExists();
}

DataManager::~DataManager() {}

void DataManager::ensureDataDirectoryExists() {
    QDir dir;
    if (!dir.exists(dataPath)) {
        dir.mkpath(dataPath);
    }
}

QString DataManager::getDataPath() const {
    return dataPath;
}

void DataManager::setDataPath(const QString& path) {
    dataPath = path;
    ensureDataDirectoryExists();
}

QString DataManager::getProjectFilePath(const QString& projectId) const {
    return dataPath + "/project_" + projectId + ".json";
}

bool DataManager::saveProject(const Project& project) {
    QString filePath = getProjectFilePath(project.getId());
    QFile file(filePath);

    if (!file.open(QIODevice::WriteOnly)) {
        qWarning() << "No se pudo abrir el archivo para escribir:" << filePath;
        return false;
    }

    QJsonDocument doc(project.toJson());
    file.write(doc.toJson(QJsonDocument::Indented));
    file.close();

    return true;
}

bool DataManager::loadProject(const QString& projectId, Project& project) {
    QString filePath = getProjectFilePath(projectId);
    QFile file(filePath);

    if (!file.open(QIODevice::ReadOnly)) {
        qWarning() << "No se pudo abrir el archivo para leer:" << filePath;
        return false;
    }

    QByteArray data = file.readAll();
    file.close();

    QJsonDocument doc = QJsonDocument::fromJson(data);
    if (doc.isNull() || !doc.isObject()) {
        qWarning() << "Archivo JSON inválido:" << filePath;
        return false;
    }

    project = Project::fromJson(doc.object());
    return true;
}

QList<Project> DataManager::loadAllProjects() {
    QList<Project> projects;
    QDir dir(dataPath);
    
    QStringList filters;
    filters << "project_*.json";
    QFileInfoList fileList = dir.entryInfoList(filters, QDir::Files);

    for (const QFileInfo& fileInfo : fileList) {
        QFile file(fileInfo.absoluteFilePath());
        if (file.open(QIODevice::ReadOnly)) {
            QByteArray data = file.readAll();
            file.close();

            QJsonDocument doc = QJsonDocument::fromJson(data);
            if (!doc.isNull() && doc.isObject()) {
                projects.append(Project::fromJson(doc.object()));
            }
        }
    }

    return projects;
}

bool DataManager::deleteProject(const QString& projectId) {
    QString filePath = getProjectFilePath(projectId);
    return QFile::remove(filePath);
}

