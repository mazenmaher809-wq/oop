#include <QtWidgets/QApplication>
#include <QtCore/QDir>
#include <QtCore/QStandardPaths>
#include <QtCore/QTimer>
#include <QtCore/QDebug>
#include <iostream>

#include "../include/MainWindow.h"

using namespace std;

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    
    // Set application properties
    app.setApplicationName("Emergency Management System");
    app.setApplicationVersion("1.0");
    app.setOrganizationName("Emergency Systems");
    app.setOrganizationDomain("emergency.systems");
    
    // Set application style
    app.setStyle("Fusion");
    
    // Enable high DPI scaling
    app.setAttribute(Qt::AA_EnableHighDpiScaling);
    app.setAttribute(Qt::AA_UseHighDpiPixmaps);
    
    // Create and show main window
    MainWindow window;
    
    // Center window on screen
    window.move(QGuiApplication::screens().first()->geometry().center() - window.frameGeometry().center());
    
    window.show();
    
    // Start application event loop
    int result = app.exec();
    
    qDebug() << "Application exited with code:" << result;
    return result;
}
