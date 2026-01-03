#ifndef DBCONNECTION_H
#define DBCONNECTION_H

#include <QSqlDatabase>
#include <QSqlQuery>
#include <QDate>
#include <QDebug>

class DbConnection
{
public:
    DbConnection();
    void showRecord();
};

#endif // DBCONNECTION_H
