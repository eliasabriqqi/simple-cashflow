#ifndef TABLE_H
#define TABLE_H

#include <QTableWidget>
#include <QTableWidgetItem>
#include <QCheckBox>
#include "database.h"
#include "calendar.h"

using namespace std;

class Table : public QTableWidget
{

    Q_OBJECT

public:
    Table(QWidget *parent = nullptr);
    ~Table();
    int sumBalance(int balanceCol);
    int sumVatBalance(int balanceCol, int vatCol);
    int sumSelectedRowsBalance(int balanceCol);
    void fillTable(QDate startDate = QDate::currentDate(), QDate endDate = QDate::currentDate());
    QList<int> getRowId();
    int getRowNum();

public slots:
    void deleteRows(QString actionsCBValue);
};

#endif // TABLE_H
