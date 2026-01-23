#include "table.h"

Table::Table(QWidget *parent, AuthData* authdata) {

    this->setColumnCount(8);
    this->setHorizontalHeaderLabels(QStringList() << "" << "Date" << "Sum" << "Wallet" << "Counterpart" << "Operation" << "Category" << "VAT");
    this->setSortingEnabled(true);
    this->setSelectionBehavior(QAbstractItemView::SelectRows);
    this->setEditTriggers(QAbstractItemView::NoEditTriggers);
    this->setFocusPolicy(Qt::NoFocus);
    this->setStyleSheet("QTableWidget::item:selected { background-color: #d2f4f0; color: black;}");
    this->fillTable(QDate::currentDate(), QDate::currentDate().addDays(1), authdata);

}

Table::~Table() {}

double Table::sumBalance(int balanceCol)
{
    QList<QTableWidgetItem*> selectedItems = this->selectedItems();

    if (selectedItems.isEmpty()) {
        double sum = 0.0;

        for (int i = 0; i < this->rowCount(); i++) {
            QTableWidgetItem *sumItem = this->item(i, balanceCol);
            if (sumItem) {
                sum += sumItem->data(Qt::DisplayRole).toDouble();
            }
        }

        return sum;

    } else {

        QSet<int> uniqueSelectedRows;
        for (QTableWidgetItem* item : selectedItems) {
            if (item) {
                uniqueSelectedRows.insert(item->row());
            }
        }

        double totalSum = 0.0;
        for (int row : uniqueSelectedRows) {

                QTableWidgetItem* item = this->item(row, balanceCol);
                if (item) {
                    double value = item->text().toDouble();
                    totalSum += value;
                }

        }

        return totalSum;
    }
}

double Table::sumVatBalance(int balanceCol, int vatCol)
{

    QList<QTableWidgetItem*> selectedItems = this->selectedItems();

    if (selectedItems.isEmpty()) {

        double sum = 0.0;

        for (int i = 0; i < this->rowCount(); i++) {
            QTableWidgetItem *sumItem = this->item(i, balanceCol);
            QTableWidgetItem *vatItem = this->item(i, vatCol);
            if (sumItem) {
                sum += sumItem->data(Qt::DisplayRole).toDouble() * vatItem->data(Qt::DisplayRole).toDouble() / 100 * -1;
            }
        }

        return sum;

    } else {

        QSet<int> uniqueSelectedRows;
        for (QTableWidgetItem* item : selectedItems) {
            if (item) {
                uniqueSelectedRows.insert(item->row());
            }
        }
        double totalVat = 0.0;
        for (int row : uniqueSelectedRows) {

                QTableWidgetItem* balanceItem = this->item(row, balanceCol);
                QTableWidgetItem* vatItem = this->item(row, vatCol);
                if (balanceItem) {
                    double balanceValue = balanceItem->text().toDouble();
                    double vatValue = vatItem->text().toDouble();
                    totalVat += balanceValue * vatValue / 100 * -1;
                }
        }

        return totalVat;
    }

}

void Table::fillTable(QDate startDate, QDate endDate, AuthData* authdata)
{

    this->setRowCount(0);
    int currentRow = 0;

    this->setSortingEnabled(false);
    this->setColumnWidth(0, 50);
    this->setColumnWidth(7, 50);

    QSqlQuery query;
    qDebug() << "getting user table in Table::fillTable(): " + authdata->getUserTable();
    QString userTable = authdata->getUserTable();
    query.exec("SELECT id, date, sum, wallet, counterpart, operation, category, vat FROM " + userTable + " WHERE date BETWEEN '" + startDate.toString() + "' AND '" + endDate.toString() + "' ORDER BY id ASC");

    while (query.next()) {

        this->insertRow(currentRow);

        int id = query.value(0).toInt();
        QDate date = query.value(1).toDate();
        double sum = query.value(2).toDouble();
        QString wallet = query.value(3).toString();
        QString counterpart = query.value(4).toString();
        QString operation = query.value(5).toString();
        QString category = query.value(6).toString();
        double vat = query.value(7).toDouble();

        QTableWidgetItem *checkBoxItem = new QTableWidgetItem();
        checkBoxItem->setFlags(checkBoxItem->flags());
        checkBoxItem->setCheckState(Qt::Unchecked);
        checkBoxItem->setData(Qt::UserRole, id);
        this->setItem(currentRow, 0, checkBoxItem);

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

QList<int> Table::getRowId()
{
    QList<QTableWidgetItem*> checkedItems{};
    for (int i = 0; i < this->rowCount(); i++) {
        QTableWidgetItem* item = this->item(i, 0);
        if (item && item->checkState() == Qt::Checked) {
            checkedItems.append(item);
        }
    }

    QList<int> rowIdList{};
    for (int i = 0; i < checkedItems.size(); i++) {
        int id = checkedItems[i]->data(Qt::UserRole).toInt();
        rowIdList.push_back(id);
    }

    return rowIdList;
}

int Table::getRowNum()
{
    for (int i = 0; i < this->rowCount(); i++) {
        QTableWidgetItem* item = this->item(i, 0);
        if (item && item->checkState() == Qt::Checked) {
            return i;
        }
    }
    return -1;
}

void Table::deleteRows(QString actionsCBValue, AuthData* authdata)
{

    if (actionsCBValue == "Delete") {

        QList<int> rowIdList = getRowId();
        QSqlQuery query;

        QString userTable = authdata->getUserTable();

        for (int i = 0; i < rowIdList.size(); i++) {
            query.prepare("DELETE FROM " + userTable + " WHERE id = :id");
            query.bindValue(":id", rowIdList[i]);
            query.exec();
        }
    }
}
