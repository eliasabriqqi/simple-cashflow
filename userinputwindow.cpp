#include "userinputwindow.h"

UserInputWindow::UserInputWindow(QWidget *parent) {
    setModal(true);
    setFixedSize(350, 480);

    QVBoxLayout* mainDialogLayout = new QVBoxLayout(this);

    // Date Input - left, Flow Input - right

    QHBoxLayout* dateFlowHLayout = new QHBoxLayout(this);

    QVBoxLayout* inputDateLayout = new QVBoxLayout(this);
    QLabel* inputDateLabel = new QLabel("Date:", this);
    inputDateEditor = new QDateEdit(QDate::currentDate(), this);
    inputDateEditor->setFixedWidth(130);
    inputDateEditor->setCalendarPopup(true);
    inputDateEditor->setMaximumDate(QDate::currentDate());
    inputDateLayout->addWidget(inputDateLabel);
    inputDateLayout->addWidget(inputDateEditor);
    inputDateLayout->addStretch();

    QVBoxLayout* inputFlowLayout = new QVBoxLayout(this);
    QLabel* inputFlowLabel = new QLabel("Flow:", this);
    inputFlowCB = new QComboBox(this);
    inputFlowCB->addItem("expense");
    inputFlowCB->addItem("income");
    inputFlowCB->setFixedWidth(150);
    inputFlowLayout->addWidget(inputFlowLabel);
    inputFlowLayout->addWidget(inputFlowCB);
    inputFlowLayout->addStretch();

    dateFlowHLayout->addLayout(inputDateLayout);
    dateFlowHLayout->addStretch();
    dateFlowHLayout->addLayout(inputFlowLayout);

    // Sum Input

    QVBoxLayout* inputSumLayout = new QVBoxLayout(this);
    QLabel* inputSumLabel = new QLabel("Sum:", this);
    inputSumLine = new QLineEdit(this);
    inputSumLine->setFixedWidth(120);
    inputSumLayout->addWidget(inputSumLabel);
    inputSumLayout->addWidget(inputSumLine);
    inputSumLayout->addStretch();

    // Wallet Input

    QVBoxLayout* inputWalletLayout = new QVBoxLayout(this);
    QLabel* inputWalletLabel = new QLabel("Wallet:", this);
    inputWalletCB = new QComboBox(this);
    inputWalletCB->addItem("Tbank");
    inputWalletCB->addItem("Sber");
    inputWalletCB->addItem("Cash");
    inputWalletCB->setFixedWidth(120);
    inputWalletLayout->addWidget(inputWalletLabel);
    inputWalletLayout->addWidget(inputWalletCB);
    inputWalletLayout->addStretch();

    // Counterpart Input

    QVBoxLayout* inputCounterpartLayout = new QVBoxLayout(this);
    QLabel* inputCounterpartLabel = new QLabel("Counterpart:", this);
    inputCounterpartLine = new QLineEdit(this);
    inputCounterpartLine->setFixedWidth(170);
    inputCounterpartLayout->addWidget(inputCounterpartLabel);
    inputCounterpartLayout->addWidget(inputCounterpartLine);
    inputCounterpartLayout->addStretch();

    // Operation Input

    QVBoxLayout* inputOperationLayout = new QVBoxLayout(this);
    QLabel* inputOperationLabel = new QLabel("Operation:", this);
    inputOperationLine = new QLineEdit(this);
    inputOperationLine->setFixedWidth(170);
    inputOperationLayout->addWidget(inputOperationLabel);
    inputOperationLayout->addWidget(inputOperationLine);
    inputOperationLayout->addStretch();

    // Category Input & Notification

    QHBoxLayout* categoryNotificationHLayout = new QHBoxLayout(this);

    QVBoxLayout* inputCategoryLayout = new QVBoxLayout(this);
    QLabel* inputCategoryLabel = new QLabel("Category:", this);
    inputCategoryLine = new QLineEdit(this);
    inputCategoryLine->setFixedWidth(170);
    inputCategoryLayout->addWidget(inputCategoryLabel);
    inputCategoryLayout->addWidget(inputCategoryLine);
    inputCategoryLayout->addStretch();

    QVBoxLayout* notificationLayout = new QVBoxLayout(this);
    notificationLabel = new QLabel(this);
    notificationLabel->setText("Fill out every field");
    notificationLabel->setStyleSheet("QLabel { color : red; }");
    notificationLabel->setFixedWidth(150);
    notificationLabel->setVisible(false);
    notificationLayout->addWidget(notificationLabel);

    categoryNotificationHLayout->addLayout(inputCategoryLayout);
    categoryNotificationHLayout->addStretch();
    categoryNotificationHLayout->addLayout(notificationLayout);

    // VAT Input

    QHBoxLayout* inputVatBtnLayout = new QHBoxLayout(this);
    QVBoxLayout* inputVatLayout = new QVBoxLayout(this);
    QLabel* inputVatLabel = new QLabel("VAT(%):", this);
    inputVatCB = new QComboBox(this);
    inputVatCB->addItem("22");
    inputVatCB->addItem("10");
    inputVatCB->addItem("0");
    inputVatCB->setFixedWidth(50);

    connect(inputFlowCB, &QComboBox::currentTextChanged, inputVatCB, [=](){if(inputFlowCB->currentText()=="income"){inputVatCB->setEnabled(false);}else{inputVatCB->setEnabled(true);}});

    inputVatLayout->addWidget(inputVatLabel);
    inputVatLayout->addWidget(inputVatCB);
    inputVatLayout->addStretch();

    // Add & Cancel Buttons

    QHBoxLayout* buttonsLayout = new QHBoxLayout(this);
    okBtn = new QPushButton("Ok", this);
    okBtn->setFixedWidth(70);
    cancelBtn = new QPushButton("Cancel", this);
    cancelBtn->setFixedWidth(70);
    buttonsLayout->addWidget(okBtn);
    buttonsLayout->addWidget(cancelBtn);
    buttonsLayout->addStretch();
    inputVatBtnLayout->addLayout(inputVatLayout);
    inputVatBtnLayout->addStretch();
    inputVatBtnLayout->addLayout(buttonsLayout);

    mainDialogLayout->addLayout(dateFlowHLayout);
    mainDialogLayout->addLayout(inputSumLayout);
    mainDialogLayout->addLayout(inputWalletLayout);
    mainDialogLayout->addLayout(inputCounterpartLayout);
    mainDialogLayout->addLayout(inputOperationLayout);
    mainDialogLayout->addLayout(categoryNotificationHLayout);
    mainDialogLayout->addLayout(inputVatBtnLayout);

}

void UserInputWindow::setQueryString(AuthData* authdata)
{
    queryString = "";
}

QString UserInputWindow::getQueryString()
{
    return queryString;
}

void UserInputWindow::showUserInputWindow()
{
    show();
}

void UserInputWindow::execQuery(Table* table, Calendar* calendar, AuthData* authdata)
{

    if (inputSumLine->text() != "" && inputSumLine->text() != "" && inputCounterpartLine->text() != "" && inputOperationLine->text() != "" && inputCategoryLine->text() != "") {

        QSqlQuery query;
        setQueryString(authdata);
        QString queryString = getQueryString();

        query.prepare(queryString);
        query.bindValue(":date", inputDateEditor->date().toString());

        double inputSum = inputSumLine->text().toDouble();

        if (inputFlowCB->currentText() == "expense" && inputSum > 0 || inputFlowCB->currentText() == "income" && inputSum < 0) {
            inputSum = inputSum * -1;
        }

        query.bindValue(":sum", inputSum);
        query.bindValue(":wallet", inputWalletCB->currentText());
        query.bindValue(":counterpart", inputCounterpartLine->text());
        query.bindValue(":operation", inputOperationLine->text());
        query.bindValue(":category", inputCategoryLine->text());

        if (inputFlowCB->currentText() == "income") {
            inputVatCB->setCurrentText("0");
        }

        query.bindValue(":vat", inputVatCB->currentText().toDouble());

        if (table->getRowId().size() != 0) {
            query.bindValue(":id", table->getRowId().at(0));
        }

        query.exec();

        table->fillTable(calendar->startDateEditor->date(), calendar->endDateEditor->date(), authdata);

        inputSumLine->clear();
        inputCounterpartLine->clear();
        inputOperationLine->clear();
        inputCategoryLine->clear();
        notificationLabel->setVisible(false);

        this->close();

    }  else {
                notificationLabel->setVisible(true);
            }
}
