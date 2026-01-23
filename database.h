#ifndef DATABASE_H
#define DATABASE_H

#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QDate>
#include <QDebug>

class Database : public QObject
{

    Q_OBJECT

public:
    Database();
    ~Database();
    void connectToDatabase();
};

#endif // DATABASE_H
