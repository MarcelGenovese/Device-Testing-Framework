#ifndef DTF_DEVICEDRIVER_SSHDRIVER_HPP
#define DTF_DEVICEDRIVER_SSHDRIVER_HPP

#include "../IDeviceDriver.hpp"

#include <QObject>
#include <QMutex>
#include <QMutexLocker>

namespace DTF {
namespace DeviceDriver {

class SSHDriver : public QObject, public IDeviceDriver
{
    Q_OBJECT
public:
    explicit SSHDriver(ConfigChild config, QObject* parent = 0);
    virtual ~SSHDriver() {}
    static IDeviceDriver* create(ConfigChild config)
    {
        return new SSHDriver(config);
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

#endif // DTF_DEVICEDRIVER_SSHRIVER_HPP
