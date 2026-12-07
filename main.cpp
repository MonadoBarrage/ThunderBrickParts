// #include <QGuiApplication>
// #include <QQmlApplicationEngine>

// int main(int argc, char *argv[])
// {
//     QGuiApplication app(argc, argv);

//     QQmlApplicationEngine engine;
//     QObject::connect(
//         &engine,
//         &QQmlApplicationEngine::objectCreationFailed,
//         &app,
//         []() { QCoreApplication::exit(-1); },
//         Qt::QueuedConnection);
//     engine.loadFromModule("ThunderBrick", "Main");

//     return app.exec();
// }
#include "database.hpp"
#include <QGuiApplication>
#include <QtSql/QSqlDatabase>
#include <QQmlApplicationEngine>
#include <QElapsedTimer>
#include <cstdlib>
#include <qcoreapplication.h>
#include <qdatetime.h>
#include <qdebug.h>
#include <qdir.h>
#include <qlogging.h>
using namespace std;

int main(int argc, char *argv[]) {
  
    // QGuiApplication app(argc, argv);

    // QQmlApplicationEngine engine;
    // QObject::connect(
    //     &engine,
    //     &QQmlApplicationEngine::objectCreationFailed,
    //     &app,
    //     []() { QCoreApplication::exit(-1); },
    //     Qt::QueuedConnection);
    // engine.loadFromModule("ThunderBrick", "Main");

    QCoreApplication app(argc, argv);
    if(!QDir().exists("databases")){
        if(!QDir().mkdir("databases")){
            qDebug() << "Error creating databases folder";
            exit(EXIT_FAILURE);
        }
    }
    QElapsedTimer timer;
    DbManager m("databases/thunderbrick.db");

    CsvLoader loader;

    loader.readCsv("csvs/sets.csv");
    QString query = "CREATE TABLE IF NOT EXISTS SETS("
               "SET_NUM    TEXT PRIMARY KEY,"
               "NAME       TEXT,"
               "YEAR       INTEGER,"
               "THEME_ID   INTEGER,"
               "NUM_PARTS  INTEGER,"
               "IMG_URL    TEXT"
               ")";
    timer.start();
    m.loadTableFromCsv("sets", loader, query);
    qDebug() << "Loaded sets. Took " <<  timer.elapsed() << " milliseconds";


    loader.readCsv("csvs/inventories.csv");
    query = "CREATE TABLE IF NOT EXISTS INVENTORIES("
               "ID         INTEGER PRIMARY KEY,"
               "VERSION    INTEGER,"
               "SET_NUM    TEXT"
               ")";
    timer.start();
    m.loadTableFromCsv("inventories", loader, query);
    qDebug() << "Loaded inventories. Took " <<  timer.elapsed() << " milliseconds";


    loader.readCsv("csvs/inventory_parts.csv");
    query = "CREATE TABLE IF NOT EXISTS INVENTORY_PARTS("
               "ID              INTEGER PRIMARY KEY AUTOINCREMENT,"
               "INVENTORY_ID    INTEGER,"
               "PART_NUM        TEXT,"
               "COLOR_ID        INTEGER,"
               "QUANTITY        INTEGER,"
               "IS_SPARE        TEXT,"
               "IMG_URL         TEXT"
               ")";
    timer.start();
    m.loadTableFromCsv("inventory_parts", loader, query);
    qDebug() << "Loaded inventory_parts. Took " <<  timer.elapsed() << " milliseconds";


    loader.readCsv("csvs/parts.csv");
    query = "CREATE TABLE IF NOT EXISTS PARTS("
               "PART_NUM        TEXT PRIMARY KEY,"
               "NAME            TEXT,"
               "PART_CAT_ID     INTEGER,"
               "PART_MATERIAL   TEXT"
               ")";
    timer.start();
    m.loadTableFromCsv("parts", loader, query);
    qDebug() << "Loaded parts. Took " <<  timer.elapsed() << " milliseconds";
    return app.exec();
}