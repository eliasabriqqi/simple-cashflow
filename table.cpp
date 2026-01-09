#include "table.h"

Table::Table(QWidget *parent) {

    this->setColumnCount(8);
    this->setHorizontalHeaderLabels(QStringList() << "" << "Date" << "Sum" << "Wallet" << "Counterpart" << "Operation" << "Category" << "VAT");
    this->setSortingEnabled(true);
    this->setSelectionBehavior(QAbstractItemView::SelectRows);

    // db = new Database();

    this->fillTable(QDate::currentDate(), QDate::currentDate().addDays(1));

}

Table::~Table()
{

}

int Table::sumBalance(int balanceCol)
{
    int sum = 0;

    for (int i = 0; i < this->rowCount(); i++) {
         QTableWidgetItem *sumItem = this->item(i, balanceCol);
        if (sumItem) {
             sum += sumItem->data(Qt::DisplayRole).toInt();
        }
    }

    return sum;
}

int Table::sumVatBalance(int balanceCol, int vatCol)
{
    int sum = 0;

    for (int i = 0; i < this->rowCount(); i++) {
        QTableWidgetItem *sumItem = this->item(i, balanceCol);
        QTableWidgetItem *vatItem = this->item(i, vatCol);
        if (sumItem) {
            sum += sumItem->data(Qt::DisplayRole).toInt() * vatItem->data(Qt::DisplayRole).toInt() / 100 * -1;
        }
    }

    return sum;
}

void Table::fillTable(QDate startDate, QDate endDate)
{

    this->setRowCount(0);
    int currentRow = 0;

    this->setSortingEnabled(false);

    QSqlQuery query;
    query.exec("SELECT date, sum, wallet, counterpart, operation, category, vat FROM cashflow_table WHERE date BETWEEN '" + startDate.toString() + "' AND '" + endDate.toString() + "'");

    while (query.next()) {
        this->insertRow(currentRow);
        QDate date = query.value(0).toDate();
        int sum = query.value(1).toInt();
        QString wallet = query.value(2).toString();
        QString counterpart = query.value(3).toString();
        QString operation = query.value(4).toString();
        QString category = query.value(5).toString();
        int vat = query.value(6).toInt();

        QTableWidgetItem *dateItem = new QTableWidgetItem();
        dateItem->setData(Qt::DisplayRole, date);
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

    this->setSortingEnabled(true);
}
