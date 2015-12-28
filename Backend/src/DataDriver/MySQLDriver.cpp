#include "MySQLDriver.hpp"
#include "../Core.hpp"
#include <QSqlError>
#include <QSqlQuery>
#include <QSqlDriver>
#include <QUuid>

namespace DTF {
namespace DataDriver {


MySQLDriver::MySQLDriver(ConfigChild &config)
    :m_config(config)
{
    m_db = QSqlDatabase::addDatabase("QMYSQL");
    m_db.setHostName(config["host"].value().toString());
    m_db.setUserName(config["user"].value().toString());
    m_db.setPassword(config["pass"].value().toString());
    m_db.setPort(config["port"].value().toUInt());
    m_db.setDatabaseName(config["db"].value().toString());
    m_db.setConnectOptions("MYSQL_OPT_RECONNECT=1");
}

bool MySQLDriver::getConnection()
{
    CORE->log() << "[DATA] Connecting to mysql database on " + m_db.hostName();

    if(m_db.isOpen() && !QSqlQuery("SELECT null;").exec()) {
        m_db.close();
    } else if(!m_db.open()) {
        QString password = (m_config["pass"].value().toString().length())
                ? "yes" : "no";

        m_lastError = "Cannot connect to mysql database [" +
                m_config["user"].value().toString() + "@" +
                m_config["host"].value().toString() + ":" +
                m_config["port"].value().toString() +
                "] using password: " + password + " " + m_db.lastError().text();

        return false;
    }

    return true;
}

QSqlDatabase &MySQLDriver::getDb()
{
    return m_db;
}

void MySQLDriver::destroy()
{
    delete this;
}

QString MySQLDriver::lastError()
{
    return m_lastError;
}

} // namespace DataDriver
} // namespace DTF

