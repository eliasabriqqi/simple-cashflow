#include "mainwindow.h"
#include "./ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    db = new Database();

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
    table = new Table(centralWidget);
    connect(calendar->applyDateRangeBtn, &QPushButton::clicked, table, [=]() {table->fillTable(calendar->startDateEditor->date(), calendar->endDateEditor->date());});
    mainLayout->addWidget(table);

    connect(actions->actionsApplyBtn, &QPushButton::clicked, table, [=]() {table->deleteRows(actions->actionsCB->currentText());});
    connect(actions->actionsApplyBtn, &QPushButton::clicked, table, [=]() {table->fillTable(calendar->startDateEditor->date(), calendar->endDateEditor->date());});

    // Sum Balance
    int balanceColumn = 2;
    int balanceSum = table->sumBalance(balanceColumn);
    totalsum = new TotalSum(this, "Balance: ", balanceSum);

    QHBoxLayout *totalSumLayout = new QHBoxLayout();
    totalSumLayout->addWidget(totalsum->titleLabel);
    totalSumLayout->addWidget(totalsum->sumLabel);
    totalSumLayout->addStretch();
    mainLayout->addLayout(totalSumLayout);
    connect(calendar->applyDateRangeBtn, &QPushButton::clicked, totalsum, [=]() {totalsum->updateTotalSum(table->sumBalance(balanceColumn));});

    // VAT Balance
    int vatColumn = 7;
    int vatSum = table->sumVatBalance(balanceColumn, vatColumn);
    totalvat = new TotalSum(this, "Paid VAT: ", vatSum);

    QHBoxLayout *totalVatLayout = new QHBoxLayout();
    totalVatLayout->addWidget(totalvat->titleLabel);
    totalVatLayout->addWidget(totalvat->sumLabel);
    totalVatLayout->addStretch();
    mainLayout->addLayout(totalVatLayout);
    connect(calendar->applyDateRangeBtn, &QPushButton::clicked, totalvat, [=]() {totalvat->updateTotalSum(table->sumVatBalance(balanceColumn, vatColumn));});

    // Show Input Window
    UserInputWindow* userInputWindow = new UserInputWindow(this);
    userInputWindow->showInputWindowBtn = new QPushButton("+", this);
    userInputWindow->showInputWindowBtn->setFixedSize(50, 50);
    totalVatLayout->addWidget(userInputWindow->showInputWindowBtn);
    connect(userInputWindow->showInputWindowBtn, &QPushButton::clicked, userInputWindow, &UserInputWindow::showUserInputWindow);

    centralWidget->setLayout(mainLayout);
    setCentralWidget(centralWidget);

}

MainWindow::~MainWindow()
{
    delete ui;
}
