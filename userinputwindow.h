#ifndef USERINPUTWINDOW_H
#define USERINPUTWINDOW_H

#include <QDialog>
#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLineEdit>
#include <QDateEdit>
#include <QComboBox>

class UserInputWindow : public QDialog
{

    Q_OBJECT

public:
    UserInputWindow(QWidget *parent = nullptr);
    QPushButton* showInputWindowBtn{};

public slots:
    void showUserInputWindow();

};

#endif // USERINPUTWINDOW_H
