#ifndef DTF_DATADRIVER_MYSQLDRIVER_HPP
#define DTF_DATADRIVER_MYSQLDRIVER_HPP

#include "../IDataDriver.hpp"

#include <QSqlDatabase>
#include <QMutex>
#include <QObject>

namespace DTF {
namespace DataDriver {

class MySQLDriver
        : public QObject, public IDataDriver
{
  Q_OBJECT
public:
    explicit MySQLDriver(ConfigChild &config);
    virtual ~MySQLDriver() {}
    static IDataDriver* create(ConfigChild &config)
    {
        return new MySQLDriver(config);
    }

    bool getConnection();

    QSqlDatabase &getDb();

private:
    ConfigChild m_config;
    QSqlDatabase m_db;
    QString m_lastError;
    QMutex m_mutex;
    void reconnect();

    // IDataDriver interface
public:
    void destroy();
    QString lastError();
};

} // namespace DataDriver
} // namespace DTF

#endif // DTF_DATADRIVER_MYSQLDRIVER_HPP
