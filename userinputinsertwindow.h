#ifndef USERINPUTINSERTWINDOW_H
#define USERINPUTINSERTWINDOW_H

#include "userinputwindow.h"

class UserInputInsertWindow : public UserInputWindow
{
public:
    UserInputInsertWindow(QWidget *parent = nullptr);
    QPushButton* showInputInsertWindowBtn{};
    void setQueryString(AuthData* authdata) override;
    QString getQueryString() override;

private:
    QString queryString{};
};

#endif // USERINPUTINSERTWINDOW_H
