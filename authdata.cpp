#include "authdata.h"

AuthData::AuthData() {}

void AuthData::setUserEmail(QString email)
{
    userEmail = email;
}

QString AuthData::getUserEmail()
{
    return userEmail;
}

void AuthData::setUserTable(QString table)
{
    userTable = table;
}

QString AuthData::getUserTable()
{
    return userTable;
}

void AuthData::connectWithGoogle(Database* db)
{

    google = new QOAuth2AuthorizationCodeFlow(this);
    google->setRequestedScopeTokens({"email", "profile"});

    google->setAuthorizationUrl(QUrl("https://accounts.google.com/o/oauth2/auth?access_type=offline"));
    google->setTokenUrl(QUrl("https://oauth2.googleapis.com/token"));
    google->setClientIdentifier("XXX");
    google->setClientIdentifierSharedKey("XXX");
    google->setAutoRefresh(true);

    quint16 port = 62743;
    auto replyHandler = new QOAuthHttpServerReplyHandler(port, this);
    google->setReplyHandler(replyHandler);

    connect(google, &QOAuth2AuthorizationCodeFlow::authorizeWithBrowser,
            &QDesktopServices::openUrl);

    connect(google, &QOAuth2AuthorizationCodeFlow::granted, this, [=]() {

        qDebug() << "Access Token:" << google->token();
        qDebug() << "Refresh Token:" << google->refreshToken();

        google->setRefreshToken(google->refreshToken());

        QNetworkRequest request(QUrl("https://www.googleapis.com/oauth2/v3/userinfo"));

        request.setRawHeader("Authorization", QString("Bearer %1").arg(google->token()).toUtf8());

        QNetworkAccessManager* networkManager = new QNetworkAccessManager(this);

        QNetworkReply *reply = networkManager->get(request);

        connect(reply, &QNetworkReply::finished, this, [=]() {

            if (reply->error() == QNetworkReply::NoError) {

                QByteArray responseData = reply->readAll();

                QJsonParseError parseError;
                QJsonDocument doc = QJsonDocument::fromJson(responseData, &parseError);

                if (parseError.error != QJsonParseError::NoError) {

                    qDebug() << "JSON parse error:" << parseError.errorString();

                } else if (doc.isNull()) {

                    qDebug() << "Invalid or empty JSON document";

                }

                if (doc.isObject()) {

                    QJsonObject rootObj = doc.object();
                    QJsonValue email = rootObj.value("email");

                    setUserEmail(email.toString());
                    QString userEmail = getUserEmail();
                    qDebug() << "User's email is: " << userEmail;

                    db->connectToDatabase();

                    QSqlQuery checkUserQuery;
                    checkUserQuery.prepare("SELECT user_table FROM users WHERE email = :email");
                    checkUserQuery.bindValue(":email", userEmail);
                    checkUserQuery.exec();

                    if (checkUserQuery.next()) {
                        qDebug() << "User already exists";
                        QSqlQuery updateFoundUserQuery;
                        updateFoundUserQuery.prepare("UPDATE users SET access_token = :access_token, refresh_token = :refresh_token WHERE email = :email");
                        updateFoundUserQuery.bindValue(":access_token", google->token());
                        updateFoundUserQuery.bindValue(":refresh_token", google->refreshToken());
                        updateFoundUserQuery.bindValue(":email", userEmail);
                        updateFoundUserQuery.exec();

                        QString userTableNameString = checkUserQuery.value(0).toString();
                        setUserTable(userTableNameString);

                    } else {
                        QSqlQuery insertUserQuery;
                        insertUserQuery.prepare("INSERT INTO users (email, access_token, refresh_token, user_table) VALUES (:email, :access_token, :refresh_token, :user_table) RETURNING user_id");
                        insertUserQuery.bindValue(":email", userEmail);
                        insertUserQuery.bindValue(":access_token", google->token());
                        insertUserQuery.bindValue(":refresh_token", google->refreshToken());
                        insertUserQuery.bindValue(":user_table", "dds_");
                        insertUserQuery.exec();
                        qDebug() << "User successfully created without dds-unique table";

                        QString generatedId{};

                        if(insertUserQuery.next()) {
                            generatedId = insertUserQuery.value(0).toString();
                            qDebug() << "The newly generated id is: " + generatedId;
                        }

                        QSqlQuery updateUserQuery;
                        updateUserQuery.prepare("UPDATE users SET user_table = :userTableName WHERE user_id = :generatedId");
                        QString userTableNameString = "dds_" + generatedId;
                        updateUserQuery.bindValue(":userTableName", userTableNameString);
                        updateUserQuery.bindValue(":generatedId", generatedId);
                        updateUserQuery.exec();
                        qDebug() << "User successfully updated with dds-unique table";

                        QSqlQuery createDdsTable;
                        QString createTableSql = "CREATE TABLE dds_" + generatedId + "(""id serial primary key," "date DATE," "sum numeric," "wallet text," "counterpart text," "operation text," "category text," "vat smallint"")";
                        createDdsTable.exec(createTableSql);
                        qDebug() << "User dds table successfully created";

                        setUserTable(userTableNameString);

                        qDebug() << "userTable = " + userTableNameString;
                        qDebug() << "getUserTable() = " + getUserTable();
                    }

                    emit readyToAccept();

                }

            } else {

                qDebug() << "Error fetching user info:" << reply->errorString();

            }

            reply->deleteLater();

        });

        replyHandler->close();

    });

    google->grant();

}
