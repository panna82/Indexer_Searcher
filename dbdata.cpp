#include "dbdata.h"
#include "database.h"
#include "ui_dbdata.h"

dbdata::dbdata(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::dbdata)
{
    ui->setupUi(this);
    //  Чтобы всё время не вбивать руками
   /* ui->le_host->setText("981757-ca08998.tmweb.ru");
    ui->le_dbName->setText("netology_cpp");
    ui->le_login->setText("netology_usr_cpp");
    ui->le_password->setText("CppNeto3");
    ui->spB_port->setValue(5432);
*/

    ui->le_host->setText("postgres79.1gb.ru");
    ui->le_dbName->setText("xgb_panna12");
    ui->le_login->setText("xgb_panna12");
    ui->le_password->setText("NK24-wx-QDrY");
    ui->spB_port->setValue(5432);

    //Ресайзим вектор значений, по количеству полей необходимых для
    //подключения к БД
   data.resize(NUM_DATA_FOR_CONNECT_TO_DB);

}

dbdata::~dbdata()
{
    delete ui;
}

void dbdata::on_buttonBox_accepted()
{
    //Добавляем данные в контейнер и передаем в главное окно
    data[hostName] = ui->le_host->text();
    data[dbName] = ui->le_dbName->text();
    data[login] = ui->le_login->text();
    data[pass] = ui->le_password->text();
    data[port] = ui->spB_port->text();

    emit sig_sendData(data);
}

