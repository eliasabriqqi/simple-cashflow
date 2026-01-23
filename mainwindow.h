#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "database.h"
#include "authdata.h"
#include "actions.h"
#include "calendar.h"
#include "table.h"
#include "totalsum.h"
#include "userinputinsertwindow.h"
#include "userinputeditwindow.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(Database* db, AuthData* authdata);
    ~MainWindow();

private:
    Ui::MainWindow *ui;
    Table* table{};
    TotalSum* totalsum{};
    TotalSum* totalvat{};
};
#endif // MAINWINDOW_H
