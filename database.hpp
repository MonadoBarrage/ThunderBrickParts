
#include <QtSql/qsqldatabase.h>
#include <qcontainerfwd.h>
#include <qcoreapplication.h>
#include <qmap.h>
#include <qtypes.h>
#include <qvariant.h>


class CsvLoader {
public:
    CsvLoader(const QString& path = "");
    
    bool readCsv(const QString& path);

    inline QStringList getColumnNames(){
        return columnNames;
    }
    inline QMap<QString,QVariantList> getData(){
        return data;
    }
    inline bool getIsLoaded(){
        return isLoaded;
    }
    
private:
    QStringList columnNames;
    QMap<QString,QVariantList> data;
    bool isLoaded;
    
    static void ConvQString(const std::string& pStr, QString& pVal);
};

class DbManager {

public:
    DbManager(const QString& path);
    bool loadTableFromCsv(const QString& tableName, CsvLoader loader, const QString& createTableQuery);    
private:
    QSqlDatabase m_db;
};