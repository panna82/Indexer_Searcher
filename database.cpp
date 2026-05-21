#include "database.h"

DataBase::DataBase(QObject *parent)
    : QObject{parent}
{

    dataBase = new QSqlDatabase();
    modelQuery= new QSqlQueryModel(this);

}

DataBase::~DataBase()
{
    delete dataBase;
}

/*!
 * \brief Метод добавляет БД к экземпляру класса QSqlDataBase
 * \param driver драйвер БД
 * \param nameDB имя БД (Если отсутствует Qt задает имя по умолчанию)
 */
void DataBase::AddDataBase(QString driver, QString nameDB)
{
    *dataBase = QSqlDatabase::addDatabase(driver, nameDB);

}

/*!
 * \brief Метод подключается к БД
 * \param для удобства передаем контейнер с данными необходимыми для подключения
 * \return возвращает тип ошибки
 */
void DataBase::ConnectToDataBase(QVector<QString> data)
{

    dataBase->setHostName(data[hostName]);
    dataBase->setDatabaseName(data[dbName]);
    dataBase->setUserName(data[login]);
    dataBase->setPassword(data[pass]);
    dataBase->setPort(data[port].toInt());

    bool status;
    status = dataBase->open( );
    emit sig_SendStatusConnection(status);

}
/*!
 * \brief Метод производит отключение от БД
 * \param Имя БД
 */
void DataBase::DisconnectFromDataBase(QString nameDb)
{

    *dataBase = QSqlDatabase::database(nameDb);
    dataBase->close();

}
/*!
 * \brief Метод формирует запрос к БД.
 * \param request - SQL запрос
 * \return
 */
void DataBase::RequestToDB(QString request)
{
    /*createTableQuery.exec("CREATE TABLE IF NOT EXISTS documents1 (docid SERIAL PRIMARY KEY, Name VARCHAR(160) NOT NULL);");

    createTableQuery.exec("CREATE TABLE IF NOT EXISTS words1 (wordid SERIAL PRIMARY KEY, Name VARCHAR(50) NOT NULL);");

    createTableQuery.exec("CREATE TABLE IF NOT EXISTS word_stat1 (id SERIAL PRIMARY KEY, docid INTEGER NOT NULL REFERENCES documents(docid),"
                          " wordid INTEGER NOT NULL REFERENCES words(wordid), counter INTEGER NOT NULL);");
*/

        modelQuery->setQuery(request, *dataBase);
        modelQuery->setHeaderData(0, Qt::Horizontal, QObject::tr("Название файла"));
        modelQuery->setHeaderData(1, Qt::Horizontal, QObject::tr("Критерий ранжирования"));
        emit sig_SendQueryFromDB(modelQuery);
}

/*!
 * @brief Метод возвращает последнюю ошибку БД
 */
QSqlError DataBase::GetLastError()
{
    return dataBase->lastError();
}
