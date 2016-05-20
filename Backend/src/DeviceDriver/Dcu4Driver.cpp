#include "Dcu4Driver.hpp"
#include "../Core.hpp"

namespace DTF {
namespace DeviceDriver {



Dcu4Driver::Dcu4Driver(ConfigChild config, QObject *parent)
    :QObject(parent), m_config(config)
{
}

ConfigChild &Dcu4Driver::getConfig()
{
    return m_config;
}

void Dcu4Driver::destroy()
{
    delete this;
}

QObject *Dcu4Driver::getQObject()
{
    return this;
}

void Dcu4Driver::mainLoop()
{
    QMutexLocker lock(&m_lock);
    QThread::sleep(1);
}

QString Dcu4Driver::test()
{
    return "Hallo from dcu4";
}

} // namespace DeviceDriver
} // namespace DTF

