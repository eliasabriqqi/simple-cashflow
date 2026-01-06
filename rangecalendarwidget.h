#ifndef RANGECALENDARWIDGET_H
#define RANGECALENDARWIDGET_H

#include <QCalendarWidget>
#include <QPainter>
#include <QBrush>
#include <QDate>
#include <QTextCharFormat>

class RangeCalendarWidget : public QCalendarWidget
{

    Q_OBJECT

public:
    RangeCalendarWidget(QWidget *parent = nullptr);
    void setHighlightRange(const QDate &start, const QDate &end);

public slots:
    void onStartDateChanged(QDate firstDate);
    void onEndDateChanged(QDate lastDate);

protected:
    void paintCell(QPainter *painter, const QRect &rect, const QDate date) const override;

private:
    QDate startDate;
    QDate endDate;
};

#endif // RANGECALENDARWIDGET_H
