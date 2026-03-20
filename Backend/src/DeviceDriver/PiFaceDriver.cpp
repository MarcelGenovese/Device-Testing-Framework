/*#include "PiFaceDriver.hpp"
//#ifdef __arm__
namespace DTF {
namespace DeviceDriver {


PiFaceDriver::PiFaceDriver(ConfigChild config, QObject *parent)
    : QObject(parent)
{
    pfio_init();
    m_config = config;
}

QScriptValue PiFaceDriver::read(quint8 index)
{
    return pfio_digital_read(index);
}

QScriptValue PiFaceDriver::write(quint8 index, quint8 value)
{
    pfio_digital_write(index, value);
    return QScriptValue();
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
//#endif*/
