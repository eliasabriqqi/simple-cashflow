#include "calendar.h"

Calendar::Calendar(QWidget *parent) {

    createCalendarWgt();
    createDateEditor();

    applyDateRangeBtn = new QPushButton("Apply", this);

}

void Calendar::createDateEditor()
{

    QDate today = QDate::currentDate();

    startDateEditor = new QDateEdit(today, this);
    startDateEditor->setCalendarPopup(true);
    startDateEditor->setMaximumWidth(150);
    startDateEditor->setFocusPolicy(Qt::ClickFocus);
    startDateEditor->setToolTip("Pick the date");
    startDateEditor->setMaximumDate(today);
    startDateEditor->setCalendarWidget(startCalendarWgt);

    endDateEditor = new QDateEdit(today, this);
    endDateEditor->setCalendarPopup(true);
    endDateEditor->setMaximumWidth(150);
    endDateEditor->setFocusPolicy(Qt::ClickFocus);
    endDateEditor->setToolTip("Pick the date");
    endDateEditor->setMaximumDate(today);
    endDateEditor->setCalendarWidget(endCalendarWgt);

    connect(startDateEditor, &QDateEdit::dateChanged, startCalendarWgt, &RangeCalendarWidget::onStartDateChanged);
    connect(startDateEditor, &QDateEdit::dateChanged, endCalendarWgt, &RangeCalendarWidget::onStartDateChanged);
    connect(startDateEditor, &QDateEdit::dateChanged, this, &Calendar::onStartDateChanged);
    connect(endDateEditor, &QDateEdit::dateChanged, startCalendarWgt, &RangeCalendarWidget::onEndDateChanged);
    connect(endDateEditor, &QDateEdit::dateChanged, endCalendarWgt, &RangeCalendarWidget::onEndDateChanged);

}

void Calendar::createCalendarWgt()
{
    startCalendarWgt = new RangeCalendarWidget(this);
    startCalendarWgt->setGridVisible(true);

    endCalendarWgt = new RangeCalendarWidget(this);
    endCalendarWgt->setGridVisible(true);
}

void Calendar::onStartDateChanged(QDate firstDate)
{
    startDateEditor->setDate(firstDate);
    endDateEditor->setDate(firstDate);
}

