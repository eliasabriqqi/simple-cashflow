#ifndef TABLE_H
#define TABLE_H

#include <QTableWidget>
#include <QTableWidgetItem>
#include "database.h"

class Table : public QTableWidget
{

    Q_OBJECT

public:
    Table(QWidget *parent = nullptr);
    ~Table();
    int sumBalance(int balanceCol);
    int sumPaidVat(int balanceCol, int vatCol);

private:
    Database* db{};
    void fillTable(Database* db);
};

#endif // TABLE_H
