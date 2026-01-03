#include "table.h"

Table::Table(QWidget *parent) {
    this->setColumnCount(8);
    this->setHorizontalHeaderLabels(QStringList() << "" << "Date" << "Sum" << "Wallet" << "Counterpart" << "Operation" << "Category" << "VAT");
    this->setSortingEnabled(true);

    db = new Database();
    this->fillTable(db);

}

Table::~Table()
{

}

void Table::fillTable(Database *db)
{
    int currentRow = 0;

    QSqlQuery query;
    query.exec("SELECT date, sum, wallet, counterpart, operation, category, vat FROM cashflow_table");

    while (query.next()) {
        this->insertRow(currentRow);
        QString date = query.value(0).toDate().toString();
        int sum = query.value(1).toInt();
        QString wallet = query.value(2).toString();
        QString counterpart = query.value(3).toString();
        QString operation = query.value(4).toString();
        QString category = query.value(5).toString();
        int vat = query.value(6).toInt();

        QTableWidgetItem *dateItem = new QTableWidgetItem(date);
        this->setItem(currentRow, 1, dateItem);

        QTableWidgetItem *sumItem = new QTableWidgetItem();
        sumItem->setData(Qt::DisplayRole, sum);
        this->setItem(currentRow, 2, sumItem);

        QTableWidgetItem *walletItem = new QTableWidgetItem(wallet);
        this->setItem(currentRow, 3, walletItem);

        QTableWidgetItem *counterpartItem = new QTableWidgetItem(counterpart);
        this->setItem(currentRow, 4, counterpartItem);

        QTableWidgetItem *operationItem = new QTableWidgetItem(operation);
        this->setItem(currentRow, 5, operationItem);

        QTableWidgetItem *categoryItem = new QTableWidgetItem(category);
        this->setItem(currentRow, 6, categoryItem);

        QTableWidgetItem *vatItem = new QTableWidgetItem();
        vatItem->setData(Qt::DisplayRole, vat);
        this->setItem(currentRow, 7, vatItem);

        currentRow++;
    }
}
