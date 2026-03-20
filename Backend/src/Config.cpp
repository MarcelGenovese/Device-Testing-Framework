#include "Config.hpp"
#include "ConfigDriver/XMLDriver.hpp"
#include <QDebug>
namespace DTF {



Config::Config()
{
  registerDriver(DRIVER::XML, ConfigDriver::XMLDriver::create);
}



bool Config::loadConfig(Config::DRIVER type, ConfigChild &config)
{  
  IConfigDriver *driver = createDriver(type, config);
  if(!driver->load()) {
    m_lastError = driver->lastError();
    return false;
  }
  ConfigChild driverConfig = driver->getConfig();
  ConfigChild::merge(m_data, driverConfig);

  driver->destroy();

  return true;
}



bool Config::loadConfig(Config::DRIVER type)
{
  ConfigChild config;
  return loadConfig(type, config);
}



ConfigChild &Config::get(QString key)
{
  return *m_data.findChildByKey(key);
}



QList<ConfigChild> Config::getDevices()
{
    return m_data.findChildByKey("devices")->getChilds();
}



void Config::registerDriver(Config::DRIVER type,
    IConfigDriver::pCreateConfigDriver pCreate)
{
  m_driverCreateFunctions[type] = pCreate;
}



IConfigDriver *Config::createDriver(Config::DRIVER type,
    ConfigChild config)
{
  return m_driverCreateFunctions[type](config);
}

QString Config::lastError() const
{
  return m_lastError;
}

} // namespace DTF

