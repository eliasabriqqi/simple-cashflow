#include "dbconnection.h"

DbConnection::DbConnection() {
    QSqlDatabase db = QSqlDatabase::addDatabase("QPSQL");
    db.setHostName("localhost");
    db.setPort(5432);
    db.setDatabaseName("cashflow_db");
    db.setUserName("postgres");
    db.setPassword("123456");
    db.open();

}

void DbConnection::showRecord()
{
    QSqlQuery query;
    query.exec("SELECT date, sum, wallet, counterpart, operation, category, vat FROM cashflow_table");
    while(query.next()) {

        QDate date = query.value(0).toDate();
        int sum = query.value(1).toInt();
        QString wallet = query.value(2).toString();
        QString counterpart = query.value(3).toString();
        QString operation = query.value(4).toString();
        QString category = query.value(5).toString();
        int vat = query.value(6).toInt();
        qDebug() << "-- " << date << " -- " << sum << " -- " << wallet << " -- " << counterpart << " -- " << operation << " -- " << category << " -- " << vat << " --" << "\n\n";
    }

}



