#include "userinputeditwindow.h"
#include <QObject>

UserInputEditWindow::UserInputEditWindow(QWidget *parent) {
    setWindowTitle("Edit");
}

void UserInputEditWindow::setQueryString(AuthData *authdata)
{
    queryString  = "UPDATE " + authdata->getUserTable() + " SET date=:date, sum=:sum, wallet=:wallet, counterpart=:counterpart, operation=:operation, category=:category, vat=:vat WHERE id=:id";
}

void UserInputEditWindow::showUserInputWindow(QString actionsCBValue, Table* table)
{
    QList<int> rowList = table->getRowId();
    int rowNum = table->getRowNum();

     if (rowList.size() == 1 && actionsCBValue == "Edit") {

         QTableWidgetItem* date = table->item(rowNum, 1);
         QTableWidgetItem* sum = table->item(rowNum, 2);
         QTableWidgetItem* wallet = table->item(rowNum, 3);
         QTableWidgetItem* counterpart = table->item(rowNum, 4);
         QTableWidgetItem* operation = table->item(rowNum, 5);
         QTableWidgetItem* category = table->item(rowNum, 6);
         QTableWidgetItem* vat = table->item(rowNum, 7);

         QString format = "yyyy-MM-dd";
         inputDateEditor->setDate(QDate::fromString(date->text(), format));

         if(sum->text().toDouble() < 0) {
             inputFlowCB->setCurrentIndex(inputFlowCB->findText("expense"));
         } else {
             inputFlowCB->setCurrentIndex(inputFlowCB->findText("income"));
         }

         inputSumLine->setText(sum->text());
         inputWalletCB->setCurrentIndex(inputWalletCB->findText(wallet->text()));
         inputCounterpartLine->setText(counterpart->text());
         inputOperationLine->setText(operation->text());
         inputCategoryLine->setText(category->text());
         inputVatCB->setCurrentIndex(inputVatCB->findText(vat->text()));

         show();

     } else if (rowList.size() > 1 && actionsCBValue == "Edit") {
         QMessageBox::warning(this, tr("Warning"), tr("Please, check only one table record for editing"));
     }
}

QString UserInputEditWindow::getQueryString()
{
    return queryString;
}
