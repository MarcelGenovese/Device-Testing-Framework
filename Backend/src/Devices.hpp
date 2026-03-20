#ifndef DEVICES_HPP
#define DEVICES_HPP

#include "IDeviceDriver.hpp"
#include "ConfigChild.hpp"
#include "DeviceDriver/SSHDriver.hpp"
#include "DeviceDriver/ModbusTcpDriver.hpp"
#include "Device.hpp"

#include <QStringList>
#include <QMap>
#include <map>

namespace DTF
{


class Devices : public QObject
{
    Q_OBJECT
public:
    explicit Devices(QObject *parent = 0);

    void loadDevices(QList<ConfigChild>);

    bool driverExists(QString driver);

    QStringList getAvailableDrivers();

    QMap<QString, Device *> getDevices() const;
    Device *getDevice(QString deviceId) const;
    Devices *addDevice(QString deviceId, Device* device);

    void shutdown();

signals:

public slots:

private:
    QMap<QString, Device*> m_devices;
    void registerDriver(QString type,
                        IDeviceDriver::pCreateDeviceDriver pCreate);
    std::map<QString, IDeviceDriver::pCreateDeviceDriver> m_driverCreateFunctions;

};


} // namespace DTF

#endif // DEVICES_HPP
