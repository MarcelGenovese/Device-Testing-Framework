#ifndef DTF_CONFIG_HPP
#define DTF_CONFIG_HPP

#include "ConfigChild.hpp"
#include "IConfigDriver.hpp"

namespace DTF {

class Config

{
public:
    Config();

    enum DRIVER {
        XML
    };

    bool loadConfig(Config::DRIVER type, ConfigChild &ConfigChild);
    bool loadConfig(Config::DRIVER type);

    ConfigChild &get(QString key);
    QList<ConfigChild> getDevices();

    QString lastError() const;

private:
    QMap<Config::DRIVER,
    IConfigDriver::pCreateConfigDriver> m_driverCreateFunctions;

    void registerDriver(Config::DRIVER,
                        IConfigDriver::pCreateConfigDriver pCreate);

    IConfigDriver* createDriver(Config::DRIVER, ConfigChild ConfigChild);

    ConfigChild m_data;
    QString m_lastError;
};

} // namespace DTF

#endif // DTF_CONFIG_HPP
