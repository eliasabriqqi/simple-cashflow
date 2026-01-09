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
#include "database.h"

class UserInputWindow : public QDialog
{

    Q_OBJECT

public:
    UserInputWindow(QWidget *parent = nullptr);
    QPushButton* showInputWindowBtn{};

public slots:
    void showUserInputWindow();
    void execInsertQuery();

private:
    QDateEdit* inputDateEditor{};
    QComboBox* inputFlowCB{};
    QLineEdit* inputSumLine{};
    QComboBox* inputWalletCB{};
    QLineEdit* inputCounterpartLine{};
    QLineEdit* inputOperationLine{};
    QLineEdit* inputCategoryLine{};
    QComboBox* inputVatCB{};
    QLabel* notificationLabel{};

};

#endif // USERINPUTWINDOW_H
