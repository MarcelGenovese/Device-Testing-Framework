#ifndef DTF_DEVICEDRIVER_DCU4DRIVER_HPP
#define DTF_DEVICEDRIVER_DCU4DRIVER_HPP

#include "../IDeviceDriver.hpp"

namespace DTF {
namespace DeviceDriver {



class Dcu4Driver : IDeviceDriver
{
public:
    explicit Dcu4Driver(ConfigChild config);
    virtual ~Dcu4Driver() {}
    static IDeviceDriver* create(ConfigChild config)
    {
        return new Dcu4Driver(config);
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

#endif // DTF_DEVICEDRIVER_DCU4DRIVER_HPP
