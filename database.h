#ifndef DATABASE_H
#define DATABASE_H

#include <QSqlDatabase>
#include <QSqlQuery>
#include <QDate>
#include <QDebug>

class Database : public QObject
{

    Q_OBJECT

public:
    Database();
    ~Database();
};

#endif // DATABASE_H
