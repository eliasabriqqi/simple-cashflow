#ifndef AUTHDATA_H
#define AUTHDATA_H

#include <QOAuth2AuthorizationCodeFlow>
#include <QOAuthHttpServerReplyHandler>
#include <QDesktopServices>
#include <QNetworkAccessManager>
#include <QNetworkRequest>
#include <QNetworkReply>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QJsonParseError>

#include "database.h"

class AuthData : public QObject
{

    Q_OBJECT

public:
    AuthData();
    void setUserEmail(QString email);
    QString getUserEmail();
    void setUserTable(QString table);
    QString getUserTable();

public slots:
    void connectWithGoogle(Database* db);

private:
    QOAuth2AuthorizationCodeFlow *google{};
    QString userEmail{};
    QString userTable{};

signals:
    void readyToAccept();

};

#endif // AUTHDATA_H
