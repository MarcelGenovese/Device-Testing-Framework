#ifndef DTF_DEVICEDRIVER_MODBUSTCPDRIVER_HPP
#define DTF_DEVICEDRIVER_MODBUSTCPDRIVER_HPP

#include "../IDeviceDriver.hpp"

#include <QObject>
#include <QThread>
#include <QMutex>
#include <QMutexLocker>
#include <QScriptEngine>

#include <modbus/modbus.h>

namespace DTF {
namespace DeviceDriver {

class ModbusTcpDriver : public QObject, public IDeviceDriver
{
    Q_OBJECT
public:
    ModbusTcpDriver(ConfigChild config, QObject* parent = 0);
    virtual ~ModbusTcpDriver() {}
    static IDeviceDriver* create(ConfigChild config)
    {
        return new ModbusTcpDriver(config);
    }

    // IDeviceDriver interface
    ConfigChild &getConfig();
    QObject *getQObject();
    void mainLoop();

public slots:
    QString lastError();

    QScriptValue readHoldingRegisters(quint16 addr, quint16 count);
    QScriptValue readInputRegisters(quint16 addr, quint16 count);
    QScriptValue  readCoilStatus(quint16 addr, quint16 count);
    QScriptValue  readInputStatus(quint16 addr, quint16 count);
    bool forceSingleCoil(quint16 addr, bool value);
    bool forceMultipleCoils(quint16 addr, quint16 count, QScriptValue data);
    bool presetSingleRegister(quint16 addr, quint16 data);
    bool presetMultipleRegisters(quint16 addr, quint16 count, QScriptValue data);

private:
    ConfigChild m_config;
    QMutex m_lock;
    modbus_t *m_mb = 0;
    QString m_lastError;
    bool connect();
    quint8 m_retry;
    quint8 m_wait;
    QString m_host;
    quint16 m_port;
    quint32 m_timeout;

    // IDeviceDriver interface
public:
    void destroy();

};



} // namespace DeviceDriver
} // namespace DTF

#endif // DTF_DEVICEDRIVER_MODBUSTCPDRIVER_HPP
