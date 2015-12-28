#ifndef DTF_DATADRIVER_MYSQLDRIVER_HPP
#define DTF_DATADRIVER_MYSQLDRIVER_HPP

#include "../IDataDriver.hpp"

#include <QSqlDatabase>
#include <QMutex>

namespace DTF {
namespace DataDriver {

class MySQLDriver
        : public IDataDriver
{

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

    // IDataDriver interface
public:
    void destroy();
    QString lastError();
};

} // namespace DataDriver
} // namespace DTF

#endif // DTF_DATADRIVER_MYSQLDRIVER_HPP
