#include "MySQLDriver.hpp"
#include "../Core.hpp"
#include <QSqlError>
#include <QSqlQuery>
#include <QSqlDriver>
#include <QUuid>
#include <QTimer>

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
  if(m_db.isOpen() && !QSqlQuery("SELECT null;").exec()) {
    CORE->log().warning("[DATA] Connection to mysql database lost");
    m_db.close();

    reconnect();
  } else if(!m_db.open()) {
    CORE->log() << "[DATA] Connecting to mysql database on " + m_db.hostName();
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

void MySQLDriver::reconnect()
{
  bool retVal = getConnection();

  if(!retVal) {
    CORE->log().warning("[DATA] " + lastError());
    if(m_config["reconnect"].value().toUInt()) {
      CORE->log().info("[DATA] Reconnecting in " +
                       m_config["reconnect"].value().toString() + " seconds");
      QTimer::singleShot(m_config["reconnect"].value().toUInt()*1000,
          this, &MySQLDriver::reconnect);
    } else {
      CORE->log().fatal("[DATA] error no value configured in [data][reconnect]");
    }
  }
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

