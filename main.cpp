#include "mainwindow.h"
#include <QApplication>
# include "dbconnection.h"


int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    MainWindow w;
    w.show();
    DbConnection dbcon;
    dbcon.showRecord();
    return a.exec();
}
