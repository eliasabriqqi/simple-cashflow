#include "authwindow.h"

AuthWindow::AuthWindow(Database* db, AuthData* authdata) {
    setModal(true);
    setFixedSize(500, 500);
    setWindowTitle("Sign in");

    QVBoxLayout* authWindowLayout = new QVBoxLayout(this);
    QLabel* inputDateLabel = new QLabel("Authorize with Google", this);
    QPushButton* authorizeBtn = new QPushButton("Sign in", this);
    authorizeBtn->setFixedWidth(100);
    authWindowLayout->setAlignment(Qt::AlignHCenter);
    authWindowLayout->addStretch();
    authWindowLayout->addWidget(inputDateLabel);
    authWindowLayout->addWidget(authorizeBtn);
    authWindowLayout->addStretch();

    connect(authorizeBtn, &QPushButton::clicked, authdata, [=] () {
        authdata->connectWithGoogle(db);
    });

    connect(authdata, &AuthData::readyToAccept, this, &AuthWindow::accept);
}
