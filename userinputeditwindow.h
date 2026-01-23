#ifndef USERINPUTEDITWINDOW_H
#define USERINPUTEDITWINDOW_H

#include "userinputwindow.h"
#include <QMessageBox>

class UserInputEditWindow : public UserInputWindow
{

    Q_OBJECT

public:
    UserInputEditWindow(QWidget *parent = nullptr);
    void setQueryString(AuthData* authdata) override;
    QString getQueryString() override;

public slots:
    void showUserInputWindow(QString actionsCBValue, Table* table);

private:
    QString queryString{};
};

#endif // USERINPUTEDITWINDOW_H
