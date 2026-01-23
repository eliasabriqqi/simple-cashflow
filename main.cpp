#include "database.h"
#include "authdata.h"
#include "authwindow.h"
#include "mainwindow.h"
#include <QApplication>


int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    Database* db = new Database();
    AuthData* authdata = new AuthData;
    AuthWindow aw(db, authdata);
    int awResult = aw.exec();

    if (awResult == QDialog::Accepted) {

        MainWindow w(db, authdata);
        w.setWindowIcon(QIcon(":/appicon.ico"));
        w.show();
        return a.exec();

    } else {
        return 0;
    }
}
