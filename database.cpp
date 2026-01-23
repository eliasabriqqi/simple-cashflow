#include "database.h"

Database::Database() {}

Database::~Database() {}

void Database::connectToDatabase()
{
    QSqlDatabase db = QSqlDatabase::addDatabase("QPSQL");
    db.setHostName("fecumofreple.beget.app");
    db.setPort(5432);
    db.setDatabaseName("cashflow_bd");
    db.setUserName("cloud_user");
    db.setPassword("69&pMQf1dx85");
    if (db.open()) {
        qDebug() << "Successfully connected to db";
    } else {
        qDebug() << "Connection Error:" << db.lastError().text();
    }
}

