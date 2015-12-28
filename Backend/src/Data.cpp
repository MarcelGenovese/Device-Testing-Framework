#include "Data.hpp"
#include "Core.hpp"
#include "DataDriver/MySQLDriver.hpp"

namespace DTF {



Data::Data(QObject *parent) : QObject(parent)
{
    registerDriver("mysql", DataDriver::MySQLDriver::create);

    connect(&m_gc, &QTimer::timeout, this, &Data::gc);
    QTimer::singleShot(0, this, &Data::gc);
}



Data::~Data()
{
    if(m_driver)
        m_driver->destroy();
}



void Data::loadDriver(ConfigChild config)
{
    QString type = config["driver"].value().toString();

    if(m_driver) {
        m_driver->destroy();
        m_driver = 0;
    }

    m_driver = driverCreateFunctions[type](config);
}



IDataDriver &Data::db()
{
    return *m_driver;
}



void Data::registerDriver(QString type,
                              IDataDriver::pCreateDataDriver pCreate)
{
    driverCreateFunctions[type] = pCreate;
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
    //db()->deleteExpiredSessions();
}


} // namespace DTF

