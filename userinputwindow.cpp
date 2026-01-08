#include "userinputwindow.h"

UserInputWindow::UserInputWindow(QWidget *parent) {
    setModal(true);
    setWindowTitle("Add new expenses");
    setFixedSize(400, 500);

    QVBoxLayout* mainDialogLayout = new QVBoxLayout(this);

    // Date Input - left, Flow Input - right

    QHBoxLayout* hLayout = new QHBoxLayout(this);

    QVBoxLayout* inputDateLayout = new QVBoxLayout(this);
    QLabel* inputDateLabel = new QLabel("Date:", this);
    QDateEdit* inutDateEditor = new QDateEdit(QDate::currentDate(), this);
    inutDateEditor->setFixedWidth(150);
    inutDateEditor->setCalendarPopup(true);
    inutDateEditor->setMaximumDate(QDate::currentDate());
    inputDateLayout->addWidget(inputDateLabel);
    inputDateLayout->addWidget(inutDateEditor);

    QVBoxLayout* inputFlowLayout = new QVBoxLayout(this);
    QLabel* inputFlowLabel = new QLabel("Flow:", this);
    QComboBox* inutFlowCB = new QComboBox(this);
    inutFlowCB->addItem("expense");
    inutFlowCB->addItem("income");
    inutFlowCB->setFixedWidth(150);
    inputFlowLayout->addWidget(inputFlowLabel);
    inputFlowLayout->addWidget(inutFlowCB);

    hLayout->addLayout(inputDateLayout);
    hLayout->addStretch();
    hLayout->addLayout(inputFlowLayout);


    // Sum Input

    QVBoxLayout* inputSumLayout = new QVBoxLayout(this);
    QLabel* inputSumLabel = new QLabel("Sum:", this);
    QLineEdit* inutSumLine = new QLineEdit(this);
    inutSumLine->setFixedWidth(150);
    inputSumLayout->addWidget(inputSumLabel);
    inputSumLayout->addWidget(inutSumLine);
    inputSumLayout->addStretch();

    // Wallet Input

    QVBoxLayout* inputWalletLayout = new QVBoxLayout(this);
    QLabel* inputWalletLabel = new QLabel("Wallet:", this);
    QComboBox* inutWalletCB = new QComboBox(this);
    inutWalletCB->addItem("Tbank");
    inutWalletCB->addItem("Sber");
    inutWalletCB->addItem("Cash");
    inutWalletCB->setFixedWidth(150);
    inputWalletLayout->addWidget(inputWalletLabel);
    inputWalletLayout->addWidget(inutWalletCB);
    inputWalletLayout->addStretch();

    // Counterpart Input

    QVBoxLayout* inputCounterpartLayout = new QVBoxLayout(this);
    QLabel* inputCounterpartLabel = new QLabel("Counterpart:", this);
    QLineEdit* inutCounterpartLine = new QLineEdit(this);
    inutCounterpartLine->setFixedWidth(150);
    inputCounterpartLayout->addWidget(inputCounterpartLabel);
    inputCounterpartLayout->addWidget(inutCounterpartLine);
    inputCounterpartLayout->addStretch();

    // Operation Input

    QVBoxLayout* inputOperationLayout = new QVBoxLayout(this);
    QLabel* inputOperationLabel = new QLabel("Operation:", this);
    QLineEdit* inutOperationLine = new QLineEdit(this);
    inutOperationLine->setFixedWidth(150);
    inputOperationLayout->addWidget(inputOperationLabel);
    inputOperationLayout->addWidget(inutOperationLine);
    inputOperationLayout->addStretch();

    // Category Input

    QVBoxLayout* inputCategoryLayout = new QVBoxLayout(this);
    QLabel* inputCategoryLabel = new QLabel("Category:", this);
    QLineEdit* inutCategoryLine = new QLineEdit(this);
    inutCategoryLine->setFixedWidth(150);
    inputCategoryLayout->addWidget(inputCategoryLabel);
    inputCategoryLayout->addWidget(inutCategoryLine);
    inputCategoryLayout->addStretch();

    // VAT Input

    QHBoxLayout* inputVatBtnLayout = new QHBoxLayout(this);
    QVBoxLayout* inputVatLayout = new QVBoxLayout(this);
    QLabel* inputVatLabel = new QLabel("VAT:", this);
    QComboBox* inutVatCB = new QComboBox(this);
    inutVatCB->addItem("22%");
    inutVatCB->addItem("10%");
    inutVatCB->addItem("0");
    inutVatCB->setFixedWidth(70);
    inputVatLayout->addWidget(inputVatLabel);
    inputVatLayout->addWidget(inutVatCB);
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
    mainDialogLayout->addLayout(inputCategoryLayout);
    mainDialogLayout->addLayout(inputVatBtnLayout);

}

void UserInputWindow::showUserInputWindow()
{
    show();
}
