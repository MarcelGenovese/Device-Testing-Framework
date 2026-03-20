#include "Device.hpp"

#include "Device.hpp"
#include "Core.hpp"

namespace DTF
{



Device::Device(ConfigChild config, IDeviceDriver* device, QObject *parent)
    :QObject(parent), m_device(device), m_config(config)
{

}



IDeviceDriver *Device::getDriver() const
{
    return m_device;
}



ConfigChild Device::getConfig() const
{
    return m_config;
}

bool Device::running() const
{
    return m_running;
}



void Device::bootstrap()
{
    // Do initialization of driver etc. here non blocking or with processEvents()
    while(running()){
        getDriver()->mainLoop();
        QCoreApplication::processEvents();
    }

}



void Device::shutdown()
{
    // Shutdown and cleanup code here ...
    m_running = false;
    getThread()->quit();
}



Device::~Device()
{
    if(getDriver() != NULL) {
        getDriver()->destroy();
        m_device = NULL;
    }
}



QThread *Device::getThread()
{
    return &m_thread;
}


} // namespace DTF

