#ifndef DTF_DEVICEDRIVER_MODBUSTCPDRIVER_HPP
#define DTF_DEVICEDRIVER_MODBUSTCPDRIVER_HPP

#include "../IDeviceDriver.hpp"

namespace DTF {
namespace DeviceDriver {



class ModbusTcpDriver : public IDeviceDriver
{
public:
    ModbusTcpDriver(ConfigChild config);
    virtual ~ModbusTcpDriver() {}
    static IDeviceDriver* create(ConfigChild config)
    {
        return new ModbusTcpDriver(config);
    }

    // IDeviceDriver interface
    ConfigChild &getConfig();

private:
    ConfigChild m_config;

    // IDeviceDriver interface
public:
    void destroy();
};



} // namespace DeviceDriver
} // namespace DTF

#endif // DTF_DEVICEDRIVER_MODBUSTCPDRIVER_HPP
