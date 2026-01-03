#include "database.h"

Database::Database() {
    QSqlDatabase db = QSqlDatabase::addDatabase("QPSQL");
    db.setHostName("localhost");
    db.setPort(5432);
    db.setDatabaseName("cashflow_db");
    db.setUserName("postgres");
    db.setPassword("123456");
    db.open();
}

Database::~Database()
{

}


