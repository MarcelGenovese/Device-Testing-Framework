#ifndef IDEVICEDRIVER
#define IDEVICEDRIVER

#include "ConfigChild.hpp"
#include <QObject>

namespace DTF
{

class IDeviceDriver
{
public:
    typedef  IDeviceDriver* (*pCreateDeviceDriver)(ConfigChild);

    virtual ConfigChild &getConfig() = 0;
    virtual void destroy() = 0;

    virtual QObject* getQObject() = 0;
    virtual void mainLoop() = 0;

};


} // namespace DTF

#endif // IDEVICEDRIVER

