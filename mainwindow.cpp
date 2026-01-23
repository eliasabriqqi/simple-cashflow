#include "mainwindow.h"
#include "./ui_mainwindow.h"

MainWindow::MainWindow(Database* db, AuthData* authdata)
    : QMainWindow()
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    setWindowTitle("Simple Cash Flow");

    QWidget* centralWidget = new QWidget(this);
    QVBoxLayout* mainLayout = new QVBoxLayout();

    // Actions & Calendar
    QHBoxLayout *actionsCalendarHLayout = new QHBoxLayout();
    QHBoxLayout *actionsLayout = new QHBoxLayout();
    Actions* actions = new Actions(this);
    actions->actionsCB = new QComboBox(this);
    actions->actionsCB->addItem("Edit");
    actions->actionsCB->addItem("Delete");
    actions->actionsCB->setFixedWidth(100);
    actions->actionsApplyBtn = new QPushButton("Apply", this);
    actions->actionsApplyBtn->setFixedWidth(50);
    actionsLayout->addWidget(actions->actionsCB);
    actionsLayout->addWidget(actions->actionsApplyBtn);
    actionsLayout->addStretch();

    QHBoxLayout *calendarLayout = new QHBoxLayout();
    Calendar* calendar = new Calendar(this);
    calendarLayout->addWidget(calendar->startDateEditor);
    calendarLayout->addWidget(calendar->endDateEditor);
    calendarLayout->addWidget(calendar->applyDateRangeBtn);
    calendarLayout->addStretch();

    actionsCalendarHLayout->addLayout(actionsLayout);
    actionsCalendarHLayout->addStretch();
    actionsCalendarHLayout->addLayout(calendarLayout);

    mainLayout->addLayout(actionsCalendarHLayout);

    // Table
    qDebug() << "getting user table in MainWindow: " + authdata->getUserTable();
    table = new Table(centralWidget, authdata);
    connect(calendar->applyDateRangeBtn, &QPushButton::clicked, table, [=]() {table->fillTable(calendar->startDateEditor->date(), calendar->endDateEditor->date(), authdata);});
    mainLayout->addWidget(table);

    connect(actions->actionsApplyBtn, &QPushButton::clicked, table, [=]() {table->deleteRows(actions->actionsCB->currentText(), authdata);});

    // Sum Balance
    int balanceColumn = 2;
    double balanceSum = table->sumBalance(balanceColumn);
    totalsum = new TotalSum(this, "Balance: ", balanceSum);

    QHBoxLayout *sumVatBtnHLayout = new QHBoxLayout();
    QVBoxLayout *sumVatVLayout = new QVBoxLayout();
    QHBoxLayout *totalSumLayout = new QHBoxLayout();
    totalSumLayout->addWidget(totalsum->titleLabel);
    totalSumLayout->addWidget(totalsum->sumLabel);
    totalSumLayout->addStretch();
    connect(calendar->applyDateRangeBtn, &QPushButton::clicked, totalsum, [=]() {totalsum->updateTotalSum(table->sumBalance(balanceColumn));});
    connect(table->selectionModel(), &QItemSelectionModel::selectionChanged, totalsum, [=]() {totalsum->updateTotalSum(table->sumBalance(balanceColumn));});

    // VAT Balance
    int vatColumn = 7;
    double vatSum = table->sumVatBalance(balanceColumn, vatColumn);
    totalvat = new TotalSum(this, "Paid VAT: ", vatSum);

    QHBoxLayout *totalVatLayout = new QHBoxLayout();
    totalVatLayout->addWidget(totalvat->titleLabel);
    totalVatLayout->addWidget(totalvat->sumLabel);
    totalVatLayout->addStretch();
    sumVatVLayout->addLayout(totalSumLayout);
    sumVatVLayout->addLayout(totalVatLayout);
    connect(calendar->applyDateRangeBtn, &QPushButton::clicked, totalvat, [=]() {totalvat->updateTotalSum(table->sumVatBalance(balanceColumn, vatColumn));});
    connect(table->selectionModel(), &QItemSelectionModel::selectionChanged, totalvat, [=]() {totalvat->updateTotalSum(table->sumVatBalance(balanceColumn, vatColumn));});

    // Show Input Insert Window
    QHBoxLayout *showInsertWindowBtnLayout = new QHBoxLayout();
    UserInputInsertWindow* userInputInsertWindow = new UserInputInsertWindow(this);
    userInputInsertWindow->showInputInsertWindowBtn = new QPushButton("+", this);
    userInputInsertWindow->showInputInsertWindowBtn->setFixedSize(50, 50);
    showInsertWindowBtnLayout->addWidget(userInputInsertWindow->showInputInsertWindowBtn);
    sumVatBtnHLayout->addLayout(sumVatVLayout);
    sumVatBtnHLayout->addLayout(showInsertWindowBtnLayout);
    mainLayout->addLayout(sumVatBtnHLayout);
    connect(userInputInsertWindow->showInputInsertWindowBtn, &QPushButton::clicked, userInputInsertWindow, &UserInputInsertWindow::showUserInputWindow);
    connect(userInputInsertWindow->okBtn, &QPushButton::clicked, userInputInsertWindow, [=]() {userInputInsertWindow->execQuery(table, calendar, authdata);});
    connect(userInputInsertWindow->cancelBtn, &QPushButton::clicked, userInputInsertWindow, &QDialog::close);
    connect(userInputInsertWindow->okBtn, &QPushButton::clicked, totalsum, [=]() {totalsum->updateTotalSum(table->sumBalance(balanceColumn));});
    connect(userInputInsertWindow->okBtn, &QPushButton::clicked, totalvat, [=]() {totalvat->updateTotalSum(table->sumVatBalance(balanceColumn, vatColumn));});

    // Show Input Edit Window
    UserInputEditWindow* userInputEditWindow = new UserInputEditWindow(this);
    connect(actions->actionsApplyBtn, &QPushButton::clicked, userInputEditWindow, [=]() {userInputEditWindow->showUserInputWindow(actions->actionsCB->currentText(), table);});
    connect(userInputEditWindow->cancelBtn, &QPushButton::clicked, userInputEditWindow, &QDialog::close);
    connect(userInputEditWindow->okBtn, &QPushButton::clicked, userInputEditWindow, [=]() {userInputEditWindow->execQuery(table, calendar, authdata);});
    connect(actions->actionsApplyBtn, &QPushButton::clicked, table, [=]() {if(actions->actionsCB->currentText() == "Delete") {table->fillTable(calendar->startDateEditor->date(), calendar->endDateEditor->date(), authdata);} ;});
    connect(userInputEditWindow->okBtn, &QPushButton::clicked, totalsum, [=]() {totalsum->updateTotalSum(table->sumBalance(balanceColumn));});
    connect(userInputEditWindow->okBtn, &QPushButton::clicked, totalvat, [=]() {totalvat->updateTotalSum(table->sumVatBalance(balanceColumn, vatColumn));});

    centralWidget->setLayout(mainLayout);
    setCentralWidget(centralWidget);

}

MainWindow::~MainWindow()
{
    delete ui;
}
