#include "mainwindow.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    // Настройка стиля приложения
    app.setStyle("Fusion");

    MainWindow window;
    window.setWindowTitle("CRM System - Учет клиентов и заказов");
    window.show();

    return app.exec();
}
