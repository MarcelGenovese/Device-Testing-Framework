#ifndef DEVICE_HPP
#define DEVICE_HPP

#include "IDeviceDriver.hpp"
#include "ConfigChild.hpp"

#include <QThread>
#include <QObject>

namespace DTF
{


class Device : public QObject
{
    Q_OBJECT

public:
    explicit Device(ConfigChild config, IDeviceDriver* device = 0, QObject *parent = 0);
    ~Device();

    QThread* getThread();

    IDeviceDriver *getDriver() const;
    ConfigChild getConfig() const;

    bool running() const;

private:
    IDeviceDriver* m_device;
    QThread m_thread;
    ConfigChild m_config;
    bool m_running = true;

signals:

public slots:
    void bootstrap();
    void shutdown();

};


} // namespace DTF

#endif // DEVICE_HPP
