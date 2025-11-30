#include "views/MainWindow.h"
#include <QApplication>
#include <QStyleFactory>

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    
    // Configuración de la aplicación
    app.setApplicationName("Trello Manager");
    app.setApplicationVersion("1.0");
    app.setOrganizationName("TrelloManager");
    
    // Establecer estilo moderno
    app.setStyle(QStyleFactory::create("Fusion"));
    
    // Configurar paleta de colores moderna
    QPalette palette;
    palette.setColor(QPalette::Window, QColor(250, 250, 250));
    palette.setColor(QPalette::WindowText, Qt::black);
    palette.setColor(QPalette::Base, QColor(255, 255, 255));
    palette.setColor(QPalette::AlternateBase, QColor(245, 245, 245));
    palette.setColor(QPalette::ToolTipBase, Qt::white);
    palette.setColor(QPalette::ToolTipText, Qt::black);
    palette.setColor(QPalette::Text, Qt::black);
    palette.setColor(QPalette::Button, QColor(240, 240, 240));
    palette.setColor(QPalette::ButtonText, Qt::black);
    palette.setColor(QPalette::BrightText, Qt::red);
    palette.setColor(QPalette::Link, QColor(0, 121, 191));
    palette.setColor(QPalette::Highlight, QColor(0, 121, 191));
    palette.setColor(QPalette::HighlightedText, Qt::white);
    app.setPalette(palette);
    
    // Crear y mostrar ventana principal
    MainWindow mainWindow;
    mainWindow.show();
    
    return app.exec();
}

