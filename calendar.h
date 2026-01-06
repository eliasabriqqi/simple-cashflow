#ifndef CALENDAR_H
#define CALENDAR_H

#include <QWidget>
#include <QDateEdit>
#include "rangecalendarwidget.h"
#include <QPushButton>

class Calendar : public QWidget
{
    Q_OBJECT

public:
    Calendar(QWidget *parent = nullptr);
    QDateEdit* startDateEditor{};
    QDateEdit* endDateEditor{};
    void createDateEditor();
    void createCalendarWgt();
    QPushButton* applyDateRangeBtn{};

private:
    RangeCalendarWidget* startCalendarWgt{};
    RangeCalendarWidget* endCalendarWgt{};

private slots:
    void onStartDateChanged(QDate firstDate);
};

#endif // CALENDAR_H
