#ifdef __arm__
#include "PiFaceDriver.hpp"

namespace DTF {
namespace DeviceDriver {

PiFaceDriver::PiFaceDriver(ConfigChild config, QObject *parent) : QObject(parent)
{
    pfio_init();
    m_config = config;
}

ConfigChild &PiFaceDriver::getConfig()
{
    return m_config;
}

void PiFaceDriver::destroy()
{
    pfio_deinit();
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
#endif
