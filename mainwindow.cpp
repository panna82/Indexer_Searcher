#include "mainwindow.h"
#include "./ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    //Исходное состояние виджетов
    ui->setupUi(this);
    ui->lb_statusConnect->setStyleSheet("color:red");
    ui->pb_seach->setEnabled(false);

    /*
     * Выделим память под необходимые объекты. Все они наследники
     * QObject, поэтому воспользуемся иерархией.
    */

    dataDb = new dbdata(this);
    dataBase = new DataBase(this);
    msg = new QMessageBox(this);

    //query = new QSqlQuery(dataBase->objectName());


    //Установим размер вектора данных для подключения к БД
    dataForConnect.resize(NUM_DATA_FOR_CONNECT_TO_DB);

    /*
     * Добавим БД используя стандартный драйвер PSQL и зададим имя.
    */
    dataBase->AddDataBase(POSTGRE_DRIVER, DB_NAME);
    /*
     * Устанавливаем данные для подключениея к БД.
     * Поскольку метод небольшой используем лямбда-функцию.
     */
    connect(dataDb, &dbdata::sig_sendData, this, [&](QVector<QString> receivData){
       dataForConnect = receivData;
    });

    /*
     * Соединяем сигнал, который передает ответ от БД с методом, который отображает ответ в ПИ
     */
    connect(dataBase, &::DataBase::sig_SendQueryFromDB, this, &MainWindow::ScreenQueryFromDB);
    /*
     *  Сигнал для подключения к БД
     */
    connect(dataBase, &DataBase::sig_SendStatusConnection, this, &MainWindow::ReceiveStatusConnectionToDB);


}

MainWindow::~MainWindow()
{
    delete ui;
}

/*!
 * @brief Слот отображает форму для ввода данных подключения к БД
 */
void MainWindow::on_act_addData_triggered()
{
    //Отобразим диалоговое окно. Какой метод нужно использовать?
    dataDb->show();
}

void MainWindow::on_act_connect_triggered()
{
    /*
     * Обработчик кнопки у нас должен подключаться и отключаться от БД.
     * Можно привязаться к надписи лейбла статуса. Если он равен
     * "Отключено" мы осуществляем подключение, если "Подключено" то
     * отключаемся
    */

    if(ui->lb_statusConnect->text() == "Отключено"){

        ui->lb_statusConnect->setText("Подключение");
        ui->lb_statusConnect->setStyleSheet("color : black");


        auto conn = [&]{dataBase->ConnectToDataBase(dataForConnect);};
        QtConcurrent::run(conn);

    }
    else{
        dataBase->DisconnectFromDataBase(DB_NAME);
        ui->lb_statusConnect->setText("Отключено");
        ui->act_connect->setText("Подключиться");
        ui->lb_statusConnect->setStyleSheet("color:red");
        ui->pb_seach->setEnabled(false);
    }

}
void MainWindow::ScreenQueryFromDB(QSqlQueryModel *model)
{
    ui->tb_result->setModel(model);
}

void MainWindow::ScreenTableFromDB(QSqlTableModel *model)
{
    ui->tb_result->setModel(model);

}

void MainWindow::ReceiveStatusConnectionToDB(bool status)
{
    if(status){
        ui->act_connect->setText("Отключиться");
        ui->lb_statusConnect->setText("Подключено к БД");
        ui->lb_statusConnect->setStyleSheet("color:green");
        ui->pb_seach->setEnabled(true);
    }
    else{
        dataBase->DisconnectFromDataBase(DB_NAME);
        msg->setIcon(QMessageBox::Critical);
        msg->setText(dataBase->GetLastError().text());
        ui->lb_statusConnect->setText("Отключено");
        ui->lb_statusConnect->setStyleSheet("color:red");
        msg->exec();
    }

}


void MainWindow::on_pb_seach_clicked()
{
    //введеные для анализа строку со словами разделяем на слова, анализируем их количество и делаем основной запрос в БД
    param_request = ui->le_request->text();
    list = param_request.split(QRegularExpression("\\s+"), Qt::SkipEmptyParts);

    if (list.count()>4)
    {
        QMessageBox::information(nullptr, "Сообщение", "Введено больше 4х слов. Пожалуйста, удалите лишние слова.");
    }
    else if (list.count() == 0)
    {
        QMessageBox::information(nullptr, "Сообщение", "Нужно ввести хотя бы одно слово.");
    }
    else
    {
        request = "select d.name as dname, sum(s.counter) as counter from documents as d"
            " inner join word_stat as s on d.docid = s.docid"
            " inner join words as w on w.wordid = s.wordid"
            " where w.name = '" + list.value(0) + "' or w.name = '" + list.value(1) + "' or w.name = '" +list.value(2)+ "' or w.name = '"+ list.value(3)+ "'"
            " group by d.name"
            " order by counter desc;";

       auto req = [&]{dataBase->RequestToDB(request);};
        QtConcurrent::run(req);
    }

}

void MainWindow::on_pb_readFile_clicked()
{
    QString path = ui->le_path->text();
    QFile file(path);

    if ((file.exists())&&(file.open(QIODevice::ReadOnly)))
    {
        file_txt = file.readAll();
        QString regExp = ui->le_regExp->text();
        QRegularExpression val(regExp);
        QString newStr = file_txt.replace(val, QString(" "));
        //проверка как удаляются спец символы
        ui->textBrowser->setText(newStr);
        QStringList words_list = newStr.split(QRegularExpression("\\s+"), Qt::SkipEmptyParts);

        //проверка, как текст разделяется на слова
        int n = words_list.count();
        ui->label_3->setText(ui->label_3->text() + " содержит "+ QString::number(n)+" слов(o/а).");
        for(int i = 0; i < n; i++)
        {
            ui->cb_words->addItem(words_list.value(i).toLower());
        }

        int k = ui->cb_words->count();
        ui->label_2->setText(ui->label_2->text()+" на "+QString::number(k)+" слов(o/а). ");


        //Вставка слов в таблицу БД
        int ind = path.lastIndexOf("\\");
        QString doc_name = path.mid(ind+1);

        //добавляем наименование файла в БД
        insert_query.exec("INSERT INTO documents (name) "
                          "VALUES ("+ doc_name +")");

        //добавляем слово в БД
        //тут еще должна быть проверка, существует ли уже слово в БД, но пока даже добавть в БД не могу.
        for (int i = 0; i< words_list.count();i++)
        {
            insert_query.exec("INSERT INTO words (name) "
                          "VALUES ("+ words_list.value(i) +")");
       // insert_query.exec("INSERT INTO word_stat (docid, wordid, counter) "
       //                   "VALUES ("+ words_list.value(0) +")");
        }
        file.close();
    }
    else
    {
        QMessageBox::information(nullptr, "Сообщение", " Файл не открылся! ");
    }
}

