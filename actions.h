#ifndef ACTIONS_H
#define ACTIONS_H

#include <QObject>
#include "database.h"
#include <QComboBox>
#include <QPushButton>

class Actions : public QObject
{

    Q_OBJECT

public:
    Actions(QWidget *parent = nullptr);
    QComboBox* actionsCB{};
    QPushButton* actionsApplyBtn{};
};

#endif // ACTIONS_H
