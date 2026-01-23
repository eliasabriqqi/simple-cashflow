#include "userinputinsertwindow.h"

UserInputInsertWindow::UserInputInsertWindow(QWidget *parent) {
    setWindowTitle("Add new");
}

void UserInputInsertWindow::setQueryString(AuthData* authdata)
{
    queryString = "INSERT INTO " + authdata->getUserTable() + " (date, sum, wallet, counterpart, operation, category, vat) VALUES (:date, :sum, :wallet, :counterpart, :operation, :category, :vat)";
}


QString UserInputInsertWindow::getQueryString()
{
    return queryString;
}
