#include "database.hpp"
#include <cstdlib>
#include <QtSql/QSqlQuery>
#include <QtSql/QSqlError>
#include <qcontainerfwd.h>
#include <qcoreapplication.h>
#include <qdebug.h>
#include <qfiledevice.h>
#include <qforeach.h>
#include <qhashfunctions.h>
#include <qlogging.h>
#include <QFile>
#include <qsqldatabase.h>
#include "rapidcsv.h"





DbManager::DbManager(const QString& path){
    m_db = QSqlDatabase::addDatabase("QSQLITE");
    m_db.setDatabaseName(path);
    if (!m_db.open())
    {
        qDebug() << "Error: connection with database failed";
        exit(EXIT_FAILURE);
    }
    else
    {
        qDebug() << "Database: connection ok";
    }
}

bool DbManager::loadTableFromCsv(const QString& tableName, CsvLoader loader, const QString& createTableQuery){

    if(!loader.getIsLoaded()){
        qDebug() << "Loader is not initialized";
        return false;
    }
    QSqlDatabase::database().transaction();
    QSqlQuery query;
    
    query.prepare(createTableQuery);
    if(!query.exec()){
        qDebug() << "Error creating table: " << query.lastError();
        return false;
    }

    QStringList placeholders;
    for(auto col: loader.getColumnNames()){
        placeholders << ":"+col;
        query.bindValue(":" + col,loader.getData()[col]);
    }

    QString insertString = "INSERT INTO " + tableName + "(" + loader.getColumnNames().join(",") + ") VALUES (" + 
    placeholders.join(",") + ")";

    query.prepare(insertString);
    for(auto col: loader.getColumnNames()){
        query.bindValue(":" + col,loader.getData()[col]);
    }
    
    if(!query.execBatch()){
        qDebug() << "Error inserting values into " << tableName << ": " << query.lastError();
        return false;
    }
    QSqlDatabase::database().commit();
    return true;
}

CsvLoader::CsvLoader(const QString& path){
    if(path == ""){
        return;
    }
    readCsv(path);
}

bool CsvLoader::readCsv(const QString& path){
    try {
        columnNames.clear();
        data.clear();
        isLoaded = false;

        rapidcsv::Document doc(path.toStdString());
        
        for(auto col: doc.GetColumnNames()){
            
            columnNames << QString::fromStdString(col);
            std::vector<QString> colData = doc.GetColumn<QString>(col, ConvQString);
            data.insert(QString::fromStdString(col),QVariantList(colData.begin(), colData.end()));
        }
        isLoaded = true;
        return true;

    } catch(const std::exception& e){
        qDebug() << "Error reading " << path << ": " << e.what();
        isLoaded = false;
        return false;
    }
}

void CsvLoader::ConvQString(const std::string& pStr, QString& pVal)
{
  pVal = QString::fromStdString(pStr);
}