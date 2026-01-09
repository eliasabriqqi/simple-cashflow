#include "userinputwindow.h"
#include <QDebug>

UserInputWindow::UserInputWindow(QWidget *parent) {
    setModal(true);
    setWindowTitle("Add new expenses");
    setFixedSize(400, 500);

    QVBoxLayout* mainDialogLayout = new QVBoxLayout(this);

    // Date Input - left, Flow Input - right

    QHBoxLayout* hLayout = new QHBoxLayout(this);

    QVBoxLayout* inputDateLayout = new QVBoxLayout(this);
    QLabel* inputDateLabel = new QLabel("Date:", this);
    inputDateEditor = new QDateEdit(QDate::currentDate(), this);
    inputDateEditor->setFixedWidth(150);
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

    hLayout->addLayout(inputDateLayout);
    hLayout->addStretch();
    hLayout->addLayout(inputFlowLayout);

    // Sum Input

    QVBoxLayout* inputSumLayout = new QVBoxLayout(this);
    QLabel* inputSumLabel = new QLabel("Sum:", this);
    inputSumLine = new QLineEdit(this);
    inputSumLine->setFixedWidth(150);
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
    inputWalletCB->setFixedWidth(150);
    inputWalletLayout->addWidget(inputWalletLabel);
    inputWalletLayout->addWidget(inputWalletCB);
    inputWalletLayout->addStretch();

    // Counterpart Input

    QVBoxLayout* inputCounterpartLayout = new QVBoxLayout(this);
    QLabel* inputCounterpartLabel = new QLabel("Counterpart:", this);
    inputCounterpartLine = new QLineEdit(this);
    inputCounterpartLine->setFixedWidth(150);
    inputCounterpartLayout->addWidget(inputCounterpartLabel);
    inputCounterpartLayout->addWidget(inputCounterpartLine);
    inputCounterpartLayout->addStretch();

    // Operation Input

    QVBoxLayout* inputOperationLayout = new QVBoxLayout(this);
    QLabel* inputOperationLabel = new QLabel("Operation:", this);
    inputOperationLine = new QLineEdit(this);
    inputOperationLine->setFixedWidth(150);
    inputOperationLayout->addWidget(inputOperationLabel);
    inputOperationLayout->addWidget(inputOperationLine);
    inputOperationLayout->addStretch();

    // Category Input & Notification

    QHBoxLayout* categoryNotificationHLayout = new QHBoxLayout(this);

    QVBoxLayout* inputCategoryLayout = new QVBoxLayout(this);
    QLabel* inputCategoryLabel = new QLabel("Category:", this);
    inputCategoryLine = new QLineEdit(this);
    inputCategoryLine->setFixedWidth(150);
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
    inputVatCB->setFixedWidth(70);
    inputVatLayout->addWidget(inputVatLabel);
    inputVatLayout->addWidget(inputVatCB);
    inputVatLayout->addStretch();

    // Add & Cancel Buttons

    QHBoxLayout* buttonsLayout = new QHBoxLayout(this);
    QPushButton* addBtn = new QPushButton("Add", this);
    addBtn->setFixedWidth(70);
    QPushButton* cancelBtn = new QPushButton("Cancel", this);
    cancelBtn->setFixedWidth(70);
    buttonsLayout->addWidget(addBtn);
    buttonsLayout->addWidget(cancelBtn);
    buttonsLayout->addStretch();
    inputVatBtnLayout->addLayout(inputVatLayout);
    inputVatBtnLayout->addStretch();
    inputVatBtnLayout->addLayout(buttonsLayout);

    mainDialogLayout->addLayout(hLayout);
    mainDialogLayout->addLayout(inputSumLayout);
    mainDialogLayout->addLayout(inputWalletLayout);
    mainDialogLayout->addLayout(inputCounterpartLayout);
    mainDialogLayout->addLayout(inputOperationLayout);
    mainDialogLayout->addLayout(categoryNotificationHLayout);
    mainDialogLayout->addLayout(inputVatBtnLayout);

    connect(addBtn, &QPushButton::clicked, this, &UserInputWindow::execInsertQuery);
    connect(cancelBtn, &QPushButton::clicked, this, &QDialog::close);
}

void UserInputWindow::showUserInputWindow()
{
    show();
}

void UserInputWindow::execInsertQuery()
{

    if (inputSumLine->text() != "" && inputSumLine->text() != "" && inputCounterpartLine->text() != "" && inputOperationLine->text() != "" && inputCategoryLine->text() != "") {
        QSqlQuery query;
        query.prepare("INSERT INTO cashflow_table (date, sum, wallet, counterpart, operation, category, vat) VALUES (:date, :sum, :wallet, :counterpart, :operation, :category, :vat)");
        query.bindValue(":date", inputDateEditor->date().toString());

        int inputSum = inputSumLine->text().toInt();

        if (inputFlowCB->currentText() == "expense" && inputSum > 0 || inputFlowCB->currentText() == "income" && inputSum < 0) {
            inputSum = inputSum * -1;
        }

        query.bindValue(":sum", inputSum);
        query.bindValue(":wallet", inputWalletCB->currentText());
        query.bindValue(":counterpart", inputCounterpartLine->text());
        query.bindValue(":operation", inputOperationLine->text());
        query.bindValue(":category", inputCategoryLine->text());
        query.bindValue(":vat", inputVatCB->currentText().toInt());
        query.exec();

        inputSumLine->clear();
        inputCounterpartLine->clear();
        inputOperationLine->clear();
        inputCategoryLine->clear();
        notificationLabel->setVisible(false);

        this->close();

    } else {
        notificationLabel->setVisible(true);
    }


}
