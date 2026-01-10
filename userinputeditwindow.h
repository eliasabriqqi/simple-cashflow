#ifndef USERINPUTEDITWINDOW_H
#define USERINPUTEDITWINDOW_H

#include "userinputwindow.h"
#include <QMessageBox>

class UserInputEditWindow : public UserInputWindow
{

    Q_OBJECT

public:
    UserInputEditWindow(QWidget *parent = nullptr);
    QString getQueryString() override;

public slots:
    void showUserInputWindow(QString actionsCBValue, Table* table);

private:
    QString queryString = "UPDATE cashflow_table SET date=:date, sum=:sum, wallet=:wallet, counterpart=:counterpart, operation=:operation, category=:category, vat=:vat WHERE id=:id";
};

#endif // USERINPUTEDITWINDOW_H
