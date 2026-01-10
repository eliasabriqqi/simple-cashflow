#ifndef USERINPUTINSERTWINDOW_H
#define USERINPUTINSERTWINDOW_H

#include "userinputwindow.h"

class UserInputInsertWindow : public UserInputWindow
{
public:
    UserInputInsertWindow(QWidget *parent = nullptr);
    QPushButton* showInputInsertWindowBtn{};
    QString getQueryString() override;

private:
    QString queryString = "INSERT INTO cashflow_table (date, sum, wallet, counterpart, operation, category, vat) VALUES (:date, :sum, :wallet, :counterpart, :operation, :category, :vat)";
};

#endif // USERINPUTINSERTWINDOW_H
