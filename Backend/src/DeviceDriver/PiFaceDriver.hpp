//#ifdef __arm__
/*
#ifndef DTF_DEVICEDRIVER_PIFACEDRIVER_H
#define DTF_DEVICEDRIVER_PIFACEDRIVER_H

#include <QObject>
#include <QMutex>
#include <QMutexLocker>
#include <QString>
#include <QScriptValue>
#include <QThread>
#include "../IDeviceDriver.hpp"
#include "../ConfigChild.hpp"
//#include <libpiface-1.0/pfio.h>

namespace DTF {
namespace DeviceDriver {

class PiFaceDriver : public QObject, public IDeviceDriver
{
    Q_OBJECT
public:
    PiFaceDriver(ConfigChild config, QObject *parent = 0);
    virtual ~PiFaceDriver() {}
    static IDeviceDriver* create(ConfigChild config)
    {
        return new PiFaceDriver(config);
    }

signals:

public slots:
    QScriptValue read(quint8 index);
    QScriptValue write(quint8 index, quint8 value);

    // IDeviceDriver interface
public:
    ConfigChild &getConfig();
    void destroy();
    QObject *getQObject();
    void mainLoop();

private:
    ConfigChild m_config;
    QMutex m_lock;
};

} // namespace DeviceDriver
} // namespace DTF

#endif // DTF_DEVICEDRIVER_PIFACEDRIVER_H
//#endif*/
