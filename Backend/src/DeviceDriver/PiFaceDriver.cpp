#include "PiFaceDriver.hpp"

namespace DTF {
namespace DeviceDriver {

PiFaceDriver::PiFaceDriver(ConfigChild config, QObject *parent) : QObject(parent)
{
    m_config = config;
}

ConfigChild &PiFaceDriver::getConfig()
{
    return m_config;
}

void PiFaceDriver::destroy()
{
    delete this;
}

QObject *PiFaceDriver::getQObject()
{
    return this;
}

void PiFaceDriver::mainLoop()
{
    QMutexLocker lock(&m_lock);
    QThread::sleep(1);
}

} // namespace DeviceDriver
} // namespace DTF
