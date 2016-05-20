#include "ModbusTcpDriver.hpp"

#include <QDebug>

namespace DTF {
namespace DeviceDriver {

ModbusTcpDriver::ModbusTcpDriver(ConfigChild config, QObject *parent)
    :QObject(parent), m_config(config)
{
    QString host = config["host"].value().toString();
    quint16 port = config["port"].value().toUInt();

    m_mb = modbus_new_tcp(host.toStdString().c_str(), port);

    if(m_mb == NULL) {
        m_lastError = "Error allocating modbus context";
    }
}

ConfigChild &ModbusTcpDriver::getConfig()
{
    return m_config;
}

void ModbusTcpDriver::destroy()
{
    if(m_mb) {
        if(connected()) {
            modbus_close(m_mb);
        }
        modbus_free(m_mb);
    }
    delete this;
}

QObject *ModbusTcpDriver::getQObject()
{
    return this;
}

void ModbusTcpDriver::mainLoop()
{
    QMutexLocker lock(&m_lock);
    QThread::sleep(1);
}

QString ModbusTcpDriver::lastError()
{
    QString error = m_lastError;
    m_lastError.clear();
    return error;
}

bool ModbusTcpDriver::connected()
{
    /// TODO
    m_lastError = "connected() not implemented yet.";
    return false;
}

bool ModbusTcpDriver::connect()
{
    if(m_mb) {
        if(modbus_connect(m_mb) == 0) {
            return true;
        } else {
            m_lastError = modbus_strerror(errno);
        }
    }

    return false;
}

} // namespace DeviceDriver
} // namespace DTF

