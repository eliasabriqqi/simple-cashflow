#include "userinputinsertwindow.h"

UserInputInsertWindow::UserInputInsertWindow(QWidget *parent) {
    setWindowTitle("Add new");
}


QString UserInputInsertWindow::getQueryString()
{
    return queryString;
}
