#include "totalsum.h"

TotalSum::TotalSum(QWidget *parent, QString title, int sum) {

    titleLabel = new QLabel();
    titleLabel->setText(title);

    setSumLabel(sum);
}

TotalSum::~TotalSum()
{

}

void TotalSum::setSumLabel(int sum)
{
    sumLabel = new QLabel();
    sumLabel->setText(QString::number(sum));
}

void TotalSum::updateTotalSum(int sum)
{
    sumLabel->setText(QString::number(sum));
}

