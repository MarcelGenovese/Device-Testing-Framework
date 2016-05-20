#ifndef DTF_DEVICEDRIVER_DCU4DRIVER_HPP
#define DTF_DEVICEDRIVER_DCU4DRIVER_HPP

#include "../IDeviceDriver.hpp"

#include <QObject>
#include <QMutex>
#include <QMutexLocker>

namespace DTF {
namespace DeviceDriver {

class Dcu4Driver : public QObject, public IDeviceDriver
{
    Q_OBJECT
public:
    explicit Dcu4Driver(ConfigChild config, QObject* parent = 0);
    virtual ~Dcu4Driver() {}
    static IDeviceDriver* create(ConfigChild config)
    {
        return new Dcu4Driver(config);
    }

    // IDeviceDriver interface
    ConfigChild &getConfig();
    void destroy();
    QObject *getQObject();
    void mainLoop();

public slots:
    QString test();

private:
    ConfigChild m_config;
    QMutex m_lock;

};



} // namespace DeviceDriver
} // namespace DTF

#endif // DTF_DEVICEDRIVER_DCU4DRIVER_HPP
