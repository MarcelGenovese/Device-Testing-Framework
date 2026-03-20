#ifndef DTF_DEVICEDRIVER_SSHDRIVER_HPP
#define DTF_DEVICEDRIVER_SSHDRIVER_HPP

#include "../IDeviceDriver.hpp"

#include <QObject>
#include <QMutex>
#include <QMutexLocker>
#include <libssh/libssh.h>
#include <QScriptEngine>
#include <QTimer>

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
    QScriptValue exec(QString cmd);
    QString lastError();

private:
    void startTimer();
    void stopTimer();
    void timedout();

    ConfigChild m_config;
    QMutex m_lock;
    ssh_session m_ssh = 0;
    QString m_lastError;

    QString m_host;
    QString m_user;
    QString m_pass;
    uint16_t m_port;
    uint32_t m_timeout;
    quint16 m_retry;
    quint16 m_wait;

    bool connect();
    void disconnect();

    bool timeoutOccured();

    bool m_timedout;
    bool m_timerRunning;
};



} // namespace DeviceDriver
} // namespace DTF

#endif // DTF_DEVICEDRIVER_SSHRIVER_HPP
