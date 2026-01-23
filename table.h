#ifndef TABLE_H
#define TABLE_H

#include <QTableWidget>
#include <QTableWidgetItem>
#include <QCheckBox>
#include "database.h"
#include "calendar.h"
#include "authdata.h"

using namespace std;

class Table : public QTableWidget
{

    Q_OBJECT

public:
    Table(QWidget *parent = nullptr, AuthData* authdata = nullptr);
    ~Table();
    double sumBalance(int balanceCol);
    double sumVatBalance(int balanceCol, int vatCol);
    void fillTable(QDate startDate = QDate::currentDate(), QDate endDate = QDate::currentDate(), AuthData* authdata = nullptr);
    QList<int> getRowId();
    int getRowNum();

public slots:
    void deleteRows(QString actionsCBValue, AuthData* authdata);
};

#endif // TABLE_H
