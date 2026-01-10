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
#include "table.h"
#include "calendar.h"

class UserInputWindow : public QDialog
{

    Q_OBJECT

public:
    UserInputWindow(QWidget *parent = nullptr);
    QPushButton* okBtn{};
    QPushButton* cancelBtn{};
    virtual QString getQueryString();

protected:
    QDateEdit* inputDateEditor{};
    QComboBox* inputFlowCB{};
    QLineEdit* inputSumLine{};
    QComboBox* inputWalletCB{};
    QLineEdit* inputCounterpartLine{};
    QLineEdit* inputOperationLine{};
    QLineEdit* inputCategoryLine{};
    QComboBox* inputVatCB{};
    QLabel* notificationLabel{};

public slots:
    void showUserInputWindow();
    void execQuery(Table* table, Calendar* calendar);

private:
    QString queryString{};
};

#endif // USERINPUTWINDOW_H
