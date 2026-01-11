#include "totalsum.h"

TotalSum::TotalSum(QWidget *parent, QString title, double sum) {

    titleLabel = new QLabel();
    titleLabel->setText(title);

    setSumLabel(sum);
}

TotalSum::~TotalSum()
{

}

void TotalSum::setSumLabel(double sum)
{
    sumLabel = new QLabel();
    sumLabel->setText(QString::number(sum));
}

void TotalSum::updateTotalSum(double sum)
{
    sumLabel->setText(QString::number(sum));
}

