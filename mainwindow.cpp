#include "mainwindow.h"
#include "./ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    QWidget* centralWidget = new QWidget(this);
    QVBoxLayout* mainLayout = new QVBoxLayout();

    // Calendar
    QHBoxLayout *calendarLayout = new QHBoxLayout();
    Calendar* calendar = new Calendar(this);
    calendarLayout->addWidget(calendar->startDateEditor);
    calendarLayout->addWidget(calendar->endDateEditor);
    calendarLayout->addWidget(calendar->applyPeriodBtn);
    calendarLayout->addStretch();
    mainLayout->addLayout(calendarLayout);

    // Table
    table = new Table(centralWidget);
    mainLayout->addWidget(table);

    // Sum Balance
    int balaceColumn = 2;
    int balanceSum = table->sumBalance(balaceColumn);
    totalsum = new TotalSum(this, "Balance: ", balanceSum);

    QHBoxLayout *totalSumLayout = new QHBoxLayout();
    totalSumLayout->addWidget(totalsum->titleLabel);
    totalSumLayout->addWidget(totalsum->sumLabel);
    totalSumLayout->addStretch();
    mainLayout->addLayout(totalSumLayout);

    // VAT Balance
    int vatColumn = 7;
    int vatSum = table->sumPaidVat(balaceColumn, vatColumn);
    totalvat = new TotalSum(this, "Paid VAT: ", vatSum);

    QHBoxLayout *totalVatLayout = new QHBoxLayout();
    totalVatLayout->addWidget(totalvat->titleLabel);
    totalVatLayout->addWidget(totalvat->sumLabel);
    totalVatLayout->addStretch();
    mainLayout->addLayout(totalVatLayout);

    centralWidget->setLayout(mainLayout);
    setCentralWidget(centralWidget);
}

MainWindow::~MainWindow()
{
    delete ui;
}
