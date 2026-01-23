#ifndef AUTHWINDOW_H
#define AUTHWINDOW_H

#include <QDialog>
#include <QVBoxLayout>
#include <QLabel>
#include <QPushButton>

#include "authdata.h"
#include "database.h"

class AuthWindow : public QDialog
{

    Q_OBJECT

public:
    AuthWindow(Database* db, AuthData* ad);

};

#endif // AUTHWINDOW_H
