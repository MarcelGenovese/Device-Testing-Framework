#include "Data.hpp"
#include "Core.hpp"
#include "DataDriver/MySQLDriver.hpp"

namespace DTF {



Data::Data(QObject *parent) : QObject(parent)
{
    registerDriver("mysql", DataDriver::MySQLDriver::create);
}



Data::~Data()
{
    if(m_driver)
        m_driver->destroy();
}



bool Data::loadDriver(ConfigChild config)
{
    QString type = config["driver"].value().toString();

    if(type.isEmpty() || !driverExists(type)) {
      m_lastError = "Error loading data driver " + type;
      return false;
    }

    if(m_driver) {
        m_driver->destroy();
        m_driver = 0;
    }

    m_driver = m_driverCreateFunctions[type](config);

    if(m_driver)
      return true;

    return false;
}



bool Data::init()
{
  connect(&m_gc, &QTimer::timeout, this, &Data::gc);
  QTimer::singleShot(0, this, &Data::gc);

  return true;
}

bool Data::driverExists(const QString driver)
{
  return
      (m_driverCreateFunctions.find(driver) != m_driverCreateFunctions.end());
}



IDataDriver &Data::db()
{
    return *m_driver;
}



void Data::registerDriver(QString type,
                              IDataDriver::pCreateDataDriver pCreate)
{
    m_driverCreateFunctions[type] = pCreate;
}




QString Data::lastError()
{
  QString error = m_lastError;
  m_lastError = "";

  if(error.isEmpty())
      error = db().lastError();

  return error;
}




void Data::gc()
{
  if(!m_gc.isActive()) { // Init timer first time
        m_gc.setInterval(CORE->config().get("data")
                         .findChildByKey("gc")->value().toUInt() * 1000);
        m_gc.start();
    }
#ifdef QT_DEBUG
    CORE->log().debug("[DATA] Database gc called.");
#endif
    db().getConnection(); // "touch" MySQL Database connection to reconnect
                          // if an error occurred.
    db().deleteExpiredSessions();
}


} // namespace DTF

