#include "mainwindow.h"
#include "./ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    QWidget *centralWidget = new QWidget(this);
    QVBoxLayout *mainLayout = new QVBoxLayout();

    // Table
    table = new Table(centralWidget);
    mainLayout->addWidget(table);

    // Balance
    int balaceColumn = 2;
    int balanceSum = table->sumBalance(balaceColumn);
    totalsum = new TotalSum(this, "Balance: ", balanceSum);

    QHBoxLayout *totalSumLayout = new QHBoxLayout();
    totalSumLayout->addWidget(totalsum->titleLabel, 1);
    totalSumLayout->addWidget(totalsum->sumLabel, 20);
    mainLayout->addLayout(totalSumLayout);

    // Paid VAT
    int vatColumn = 7;
    int vatSum = table->sumPaidVat(balaceColumn, vatColumn);
    totalvat = new TotalSum(this, "Paid VAT: ", vatSum);

    QHBoxLayout *totalVatLayout = new QHBoxLayout();
    totalVatLayout->addWidget(totalvat->titleLabel, 1);
    totalVatLayout->addWidget(totalvat->sumLabel, 20);
    mainLayout->addLayout(totalVatLayout);

    centralWidget->setLayout(mainLayout);
    setCentralWidget(centralWidget);
}

MainWindow::~MainWindow()
{
    delete ui;
}
