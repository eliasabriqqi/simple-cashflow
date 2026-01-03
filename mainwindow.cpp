#include "mainwindow.h"
#include "./ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->tableWidget->setColumnCount(8);
    ui->tableWidget->setHorizontalHeaderLabels(QStringList() << "" << "Date" << "Sum" << "Wallet" << "Counterpart" << "Operation" << "Category" << "VAT");
}

MainWindow::~MainWindow()
{
    delete ui;
}
