#include "Log.hpp"
#include "LogDriver/ConsoleDriver.hpp"
#include "LogDriver/DataDriver.hpp"
#include "LogDriver/Net.hpp"

#include <QMutexLocker>
#include "ConfigChild.hpp"

namespace DTF {



Log::Log(QObject *parent)
    : QObject(parent)
{
    registerDriver("console",  LogDriver::ConsoleDriver::create);
    registerDriver("data",     LogDriver::DataDriver::create);
    registerDriver("net",      LogDriver::Net::create);

    loadDriver("console", ConfigChild());
}



Log::~Log()
{
    ILogDriver *driver;

    foreach(driver, m_loadedDrivers) {
        driver->destroy();
    }

    m_loadedDrivers.clear();

}



Log &Log::operator<<(const QString msg)
{
    log(msg);
    return *this;
}



void Log::log(const QString &msg, ILogDriver::MessagePriority priority,
              const QMap<QString, QVariant> *params)
{
#ifdef QT_DEBUG
    if(m_loadedDrivers.empty())
        qWarning("No log drivers loaded");
#endif
    QMutexLocker(&this->m_mutex);

    QMap<QString, QVariant> parameters =
            (params == 0) ? QMap<QString, QVariant>() : *params ;

    ILogDriver *driver;
    foreach(driver, m_loadedDrivers) {
        driver->log(msg, priority, parameters);
    }
}


#ifdef QT_DEBUG
void Log::debug(const QString &msg, const QMap<QString, QVariant> *params)
{
    log(msg, ILogDriver::DEBUG, params);
}
#endif


void Log::info(const QString &msg, const QMap<QString, QVariant> *params)
{
    log(msg, ILogDriver::INFO, params);
}



void Log::warning(const QString &msg, const QMap<QString, QVariant> *params)
{
    log(msg, ILogDriver::WARNING, params);
}



void Log::error(const QString &msg, const QMap<QString, QVariant> *params)
{
    log(msg, ILogDriver::ERR, params);
}



void Log::fatal(const QString &msg, const QMap<QString, QVariant> *params)
{
    log(msg, ILogDriver::FATAL, params);
    emit fatalRaised(EXIT_FAILURE);
}



bool Log::loadDriver(QString driver, const ConfigChild& config)
{
    if(!driverRegistered(driver)) {
        m_lastError = "Driver not found: " + driver;
        return false;
    }

    m_loadedDrivers[driver] = m_createFunctions[driver](config);

    if(!m_loadedDrivers[driver]) {
        m_lastError = "Cannot load driver: " + driver;
        m_loadedDrivers.remove(driver);
        return false;
    }

    return true;
}

bool Log::loadDrivers(ConfigChild &config)
{
    foreach(ConfigChild driverConfig, config.getChilds()) {
        if(!loadDriver(driverConfig.findChildByKey("driver")->value().toString(), driverConfig)) {
            return false;
        }
    }

    return true;
}

QString Log::lastError()
{
    return m_lastError;
}



void Log::registerDriver(QString driver,
                         ILogDriver::pCreateLogDriver pCreate)
{
    m_createFunctions[driver] = pCreate;
}



bool Log::driverRegistered(QString driver)
{
    return (m_createFunctions.find(driver) != m_createFunctions.end()) ?
                true : false;
}

} // namespace DTF

