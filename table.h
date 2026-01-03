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
private:
    Database* db;
};

#endif // TABLE_H
