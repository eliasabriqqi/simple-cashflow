#ifndef TOTALSUM_H
#define TOTALSUM_H

#include <QLabel>

class TotalSum : public QWidget
{

    Q_OBJECT

public:
    TotalSum(QWidget *parent = nullptr, QString title = "", int sum = 0);
    ~TotalSum();
    QLabel* titleLabel{};
    QLabel* sumLabel{};
    void setSumLabel(int sum);

public slots:
    void updateTotalSum(int sum);
};

#endif // TOTALSUM_H
