#include "rangecalendarwidget.h"

RangeCalendarWidget::RangeCalendarWidget(QWidget *parent)
{

}

void RangeCalendarWidget::setHighlightRange(const QDate &start, const QDate &end)
{
    startDate = start;
    endDate = end;
    updateCells();
}

void RangeCalendarWidget::paintCell(QPainter *painter, const QRect &rect, const QDate date) const
{
    QCalendarWidget::paintCell(painter, rect, date);

    if (!startDate.isNull() && !endDate.isNull() && date >= startDate && date <= endDate) {

        painter->save();
        painter->setBrush(QBrush(QColor(173, 216, 230, 150)));
        painter->drawRect(rect);
        painter->restore();
    }
}

void RangeCalendarWidget::onStartDateChanged(QDate firstDate)
{
    setHighlightRange(firstDate, firstDate);
    startDate = firstDate;
}

void RangeCalendarWidget::onEndDateChanged(QDate lastDate)
{
    setHighlightRange(startDate, lastDate);
}
