#ifndef TOTALSUM_H
#define TOTALSUM_H

#include <QLabel>

class TotalSum : public QWidget
{

    Q_OBJECT

public:
    TotalSum(QWidget *parent = nullptr, QString title = "", double sum = 0.0);
    ~TotalSum();
    QLabel* titleLabel{};
    QLabel* sumLabel{};
    void setSumLabel(double sum);

public slots:
    void updateTotalSum(double sum);
};

#endif // TOTALSUM_H
