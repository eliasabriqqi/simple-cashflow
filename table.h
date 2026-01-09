#ifndef TABLE_H
#define TABLE_H

#include <QTableWidget>
#include <QTableWidgetItem>
#include "database.h"
#include "calendar.h"

class Table : public QTableWidget
{

    Q_OBJECT

public:
    Table(QWidget *parent = nullptr);
    ~Table();
    int sumBalance(int balanceCol);
    int sumVatBalance(int balanceCol, int vatCol);
    void fillTable(QDate startDate = QDate::currentDate(), QDate endDate = QDate::currentDate());

private:
    // Database* db{};
};

#endif // TABLE_H
