#ifndef DATA_MANAGER_H
#define DATA_MANAGER_H

#include <QString>
#include <QList>
#include "models/Project.h"

class DataManager {
public:
    static DataManager& instance();

    // Gestión de proyectos
    bool saveProject(const Project& project);
    bool loadProject(const QString& projectId, Project& project);
    QList<Project> loadAllProjects();
    bool deleteProject(const QString& projectId);

    // Configuración
    QString getDataPath() const;
    void setDataPath(const QString& path);

private:
    DataManager();
    ~DataManager();
    DataManager(const DataManager&) = delete;
    DataManager& operator=(const DataManager&) = delete;

    QString dataPath;
    QString getProjectFilePath(const QString& projectId) const;
    void ensureDataDirectoryExists();
};

#endif // DATA_MANAGER_H

