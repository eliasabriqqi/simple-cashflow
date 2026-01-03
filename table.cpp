#include "table.h"

Table::Table(QWidget *parent) {
    this->setColumnCount(8);
    this->setHorizontalHeaderLabels(QStringList() << "" << "Date" << "Sum" << "Wallet" << "Counterpart" << "Operation" << "Category" << "VAT");
    this->setSortingEnabled(true);

    db = new Database();
    db->showRecord();
}

Table::~Table()
{

}
