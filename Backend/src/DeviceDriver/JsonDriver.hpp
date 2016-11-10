#ifndef DTF_DEVICEDRIVER_JSONDRIVER_HPP
#define DTF_DEVICEDRIVER_JSONDRIVER_HPP

#include <QObject>
#include <QThread>
#include <QScriptValue>
#include <QMutex>
#include <QMutexLocker>
#include <QString>
#include "../IDeviceDriver.hpp"
#include "../ConfigChild.hpp"

namespace DTF {
namespace DeviceDriver {

class JsonDriver : public QObject, public IDeviceDriver
{
    Q_OBJECT
public:
    JsonDriver(ConfigChild config, QObject* parent = 0);
    virtual ~JsonDriver() {}
    static IDeviceDriver* create(ConfigChild config)
    {
        return new JsonDriver(config);
    }

    QScriptValue getUrl(QString url);

signals:

public slots:

    // IDeviceDriver interface
public:
    ConfigChild &getConfig();
    void destroy();
    QObject *getQObject();
    void mainLoop();

    QScriptValue lastError();

private:
    QMutex m_lock;
    ConfigChild m_config;
    QString m_lastError;
};

} // namespace DeviceDriver
} // namespace DTF

#endif // DTF_DEVICEDRIVER_JSONDRIVER_HPP
