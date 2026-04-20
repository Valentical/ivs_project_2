/**
 * @file main.cpp
 * @author Matouš Pekař (xpekarm00)
 * @brief Qt entry point
 */

#include <QApplication>
#include "mainwindow.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    MainWindow w;
    w.show();
    return app.exec();
}