#include "ModbusTcpDriver.hpp"

#include <QDebug>
#include "../Core.hpp"

#include <QMutexLocker>

namespace DTF {
namespace DeviceDriver {

ModbusTcpDriver::ModbusTcpDriver(ConfigChild config, QObject *parent)
    :QObject(parent), m_config(config)
{
    m_host = config["host"].value().toString();
    m_port = config["port"].value().toUInt();
    m_timeout = config["timeout"].value().toUInt();
    m_wait = config["wait"].value().toUInt();
    m_retry = config["retry"].value().toUInt();

    // Default values
    if(!m_wait) m_wait = 3;
    if(!m_retry) m_retry = 3;
    if(!m_timeout) m_timeout = 3000;
    if(!m_host.length()) m_host = "localhost";
    if(!m_port) m_port = 502;

    if(!connect()) {
        CORE->log().error("Cannot connect to " + m_host + ":" + QString::number(m_port));
    }
}

ConfigChild &ModbusTcpDriver::getConfig()
{
    return m_config;
}

void ModbusTcpDriver::destroy()
{
    if(m_mb) {
        modbus_close(m_mb);
        modbus_free(m_mb);
    }
    delete this;
}

QObject *ModbusTcpDriver::getQObject()
{
    return this;
}

void ModbusTcpDriver::mainLoop()
{qDebug() << "ModbusTcpDriver Main Loop";
    QMutexLocker lock(&m_lock);
    QThread::sleep(1);
}

QString ModbusTcpDriver::lastError()
{
    QString error = m_lastError;
    m_lastError.clear();
    return error;
}

QScriptValue ModbusTcpDriver::readHoldingRegisters(quint16 addr, quint16 count)
{
    QMutexLocker lock(CORE->script().mutex());
    uint16_t dest[count];
    int rc;

    for(int i = 0; i <= m_retry; i++) {
        rc = modbus_read_registers(m_mb, addr, count, &dest[0]);
        if(rc != -1) break;
        connect();
    }

    if(rc == -1) {
        m_lastError = modbus_strerror(errno);
        return false;
    }

    QList<quint16> result;
    for(int i = 0; i < count; i++) {
        result << (dest[i]/2);
    }

    return qScriptValueFromSequence(CORE->script().engine(), result);
}

QScriptValue ModbusTcpDriver::readInputRegisters(quint16 addr, quint16 count)
{
    QMutexLocker lock(CORE->script().mutex());
    uint16_t dest[count];
    int rc;

    for(int i = 0; i <= m_retry; i++) {
        rc = modbus_read_input_registers(m_mb, addr, count, &dest[0]);
        if(rc != -1) break;
        connect();
    }

    if(rc == -1) {
        m_lastError = modbus_strerror(errno);
        return false;
    }

    QList<quint16> result;
    for(int i = 0; i < count; i++) {
        result << (dest[i]/2);
    }

    return qScriptValueFromSequence(CORE->script().engine(), result);
}

QScriptValue ModbusTcpDriver::readCoilStatus(quint16 addr, quint16 count)
{
    QMutexLocker lock(CORE->script().mutex());
    uint8_t dest[count];
    int rc;

    for(int i = 0; i <= m_retry; i++) {
        rc = modbus_read_bits(m_mb, addr, count, &dest[0]);
        if(rc != -1) break;
        connect();
    }

    if(rc == -1) {
        m_lastError = modbus_strerror(errno);
        return false;
    }

    QList<quint8> result;
    for(int i = 0; i < count; i++) {
        result << dest[i];
    }

    return qScriptValueFromSequence(CORE->script().engine(), result);
}

QScriptValue ModbusTcpDriver::readInputStatus(quint16 addr, quint16 count)
{
    QMutexLocker lock(CORE->script().mutex());
    uint8_t dest[count];
    int rc;

    for(int i = 0; i <= m_retry; i++) {
        rc = modbus_read_input_bits(m_mb, addr, count, &dest[0]);
        if(rc != -1) break;
        connect();
    }

    if(rc == -1) {
        m_lastError = modbus_strerror(errno);
        return false;
    }

    QList<quint8> result;
    for(int i = 0; i < count; i++) {
        result << dest[i];
    }

    return qScriptValueFromSequence(CORE->script().engine(), result);
}

bool ModbusTcpDriver::forceSingleCoil(quint16 addr, bool value)
{
    QMutexLocker lock(CORE->script().mutex());
    for(int i = 0; i <= m_retry; i++) {
        if(modbus_write_bit(m_mb, addr, value) != -1) {
            return true;
        }
        connect();
    }

    m_lastError = modbus_strerror(errno);
    return false;
}

bool ModbusTcpDriver::forceMultipleCoils(quint16 addr, quint16 count, QScriptValue data)
{
    QMutexLocker lock(CORE->script().mutex());
    QList<quint8> dataArray;
    qScriptValueToSequence(data, dataArray);

    if(dataArray.count()) {
        uint8_t rawData[dataArray.count()];

        for(int i = 0; i < dataArray.count(); i++) {
            rawData[i] = dataArray[i];
        }

        for(int i = 1; i <= m_retry; i++) {
            if(modbus_write_bits(m_mb, addr, count, &rawData[0]) != -1) {
                return true;
            }
            connect();
        }
    }

    m_lastError = modbus_strerror(errno);
    return false;
}

bool ModbusTcpDriver::presetSingleRegister(quint16 addr, quint16 data)
{
    QMutexLocker lock(CORE->script().mutex());
    for(int i = 0; i <= m_retry; i++) {
        if(modbus_write_register(m_mb, addr, data) != -1) {
            return true;
        }
        connect();
    }

    m_lastError = modbus_strerror(errno);
    return false;
}

bool ModbusTcpDriver::presetMultipleRegisters(quint16 addr, quint16 count, QScriptValue data)
{
    QMutexLocker lock(CORE->script().mutex());
    QList<quint16> dataArray;
    qScriptValueToSequence(data, dataArray);

    if(dataArray.count()) {
        uint16_t rawData[dataArray.count()];

        for(int i = 0; i < dataArray.count(); i++) {
            rawData[i] = dataArray[i];
        }

        for(int i = 0; i <= m_retry; i++) {
            if(modbus_write_registers(m_mb, addr, count, &rawData[0]) != -1) {
                return true;
            }
            connect();
        }
    }

    m_lastError = modbus_strerror(errno);
    return false;
}

bool ModbusTcpDriver::connect()
{
    if(m_mb) {
        modbus_close(m_mb);
        modbus_free(m_mb);
    }
    m_mb = modbus_new_tcp(m_host.toStdString().c_str(), m_port);
    if(m_mb == NULL) {
        m_lastError = "Error allocating modbus context";
        return false;
    }

#ifdef QT_DEBUG
    modbus_set_debug(m_mb, 1);
#endif

    modbus_set_response_timeout(m_mb, 0, m_timeout*1000);
    if(modbus_connect(m_mb) == 0) {
        return true;
    } else {
        m_lastError = modbus_strerror(errno);
    }

    return false;
}

} // namespace DeviceDriver
} // namespace DTF

