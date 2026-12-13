#include "mainwindow.h"

#include <QApplication>
#include <QDebug>
import item;

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    MainWindow w;
    w.show();
    return QApplication::exec();
}
