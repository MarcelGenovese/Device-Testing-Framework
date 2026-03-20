#include "Devices.hpp"
#include "Core.hpp"
#include "DeviceDriver/SSHDriver.hpp"
#include "DeviceDriver/ModbusTcpDriver.hpp"
#include "DeviceDriver/FileDriver.hpp"
#include "DeviceDriver/JsonDriver.hpp"
#ifdef __arm__
//#include "DeviceDriver/PiFaceDriver.hpp"
#endif
#include <QTimer>

namespace DTF
{



Devices::Devices(QObject *parent) : QObject(parent)
{
    registerDriver("ssh",       DeviceDriver::SSHDriver::create);
    registerDriver("modbustcp", DeviceDriver::ModbusTcpDriver::create);
    registerDriver("file",      DeviceDriver::FileDriver::create);
    registerDriver("json",      DeviceDriver::JsonDriver::create);
#ifdef __arm__
    //registerDriver("piface",    DeviceDriver::PiFaceDriver::create);
#endif
}



void Devices::loadDevices(QList<ConfigChild> devices)
{
    ConfigChild device;
    foreach(device, devices) {
        CORE->log().log("[DEVICES] Loading device ["
                + device.key()
                + "] with driver [" + device["driver"].value().toString() + "]");

        if(!driverExists(device["driver"].value().toString()))
        {
            CORE->log().log("[DEVICES] Driver not found ["
                    + device["driver"].value().toString()
                    + "].", ILogDriver::FATAL);

            return;
        }

        // Load device here and inject driver.
        Device* deviceObj = new Device(device,
          m_driverCreateFunctions[device["driver"].value().toString()](device)
        );

        addDevice(device.key(),
                deviceObj
        );

        // Move device into own thread and call its bootstrap function.
        deviceObj->moveToThread(deviceObj->getThread());
        connect(deviceObj->getThread(),
                SIGNAL(started()), deviceObj, SLOT(bootstrap()));

        connect(CORE, SIGNAL(onShutdown()), deviceObj, SLOT(shutdown()),Qt::QueuedConnection);

        deviceObj->getThread()->start();
    }

}

bool Devices::driverExists(QString driver)
{
    return getAvailableDrivers().contains(driver);
}

QStringList Devices::getAvailableDrivers()
{
    QStringList result;

   for(auto i : m_driverCreateFunctions)
   {
    result << i.first;
   }

   return result;
}

QMap<QString, Device *> Devices::getDevices() const
{
    return m_devices;
}

Device *Devices::getDevice(QString deviceId) const
{
    return getDevices()[deviceId];
}

Devices *Devices::addDevice(QString deviceId, Device *device)
{
    m_devices[deviceId] = device;

    return this;
}

void Devices::shutdown()
{
    // Wait for devices to shutdown
    Device* device;
    foreach(device, getDevices())
    {
        CORE->log().log("[DEVICES] Shutdown of device with id [" +
                               device->getConfig().key()
                               + "]");
        device->getThread()->wait();
        delete device;
    }
}



void Devices::registerDriver(QString type,
                                   IDeviceDriver::pCreateDeviceDriver pCreate)
{
    m_driverCreateFunctions[type] = pCreate;
}


} // namespace DTF

