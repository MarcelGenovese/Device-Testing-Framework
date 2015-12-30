#include "ModbusTcpDriver.hpp"

namespace DTF {
namespace DeviceDriver {



ModbusTcpDriver::ModbusTcpDriver(ConfigChild config)
    :m_config(config)
{

}



ConfigChild &ModbusTcpDriver::getConfig()
{
    return m_config;
}



void ModbusTcpDriver::destroy()
{
    delete this;
}



} // namespace DeviceDriver
} // namespace DTF

