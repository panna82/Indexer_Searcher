#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QtConcurrent>
#include <QSqlQuery>
#include <QFile>
#include <QIODevice>
#include <QTextStream>
#include <QMessageBox>
#include "database.h"
#include "dbdata.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
public slots:
    void ScreenQueryFromDB(QSqlQueryModel *model);
    void ScreenTableFromDB(QSqlTableModel *model);
    void ReceiveStatusConnectionToDB(bool status);


private slots:
    void on_act_addData_triggered();
    void on_act_connect_triggered();

    void on_pb_seach_clicked();

    void on_pb_readFile_clicked();

signals:
    void sig_RequestToDb(QString request);

private:

    QVector<QString> dataForConnect; //Данные для подключения к БД.

    Ui::MainWindow *ui;

    dbdata *dataDb;
    DataBase* dataBase;
    QMessageBox* msg;

    QSqlQuery* query;

    QString createTable;
    QString request;
    QString param_request;
    QSqlQuery createTableQuery;
    QStringList list;
    QString file_txt;

    QSqlQuery insert_query;


};
#endif // MAINWINDOW_H
