#ifndef IDEVICEDRIVER
#define IDEVICEDRIVER

#include "ConfigChild.hpp"

namespace DTF
{



class IDeviceDriver
{
public:
    typedef  IDeviceDriver* (*pCreateDeviceDriver)(ConfigChild);

    virtual ConfigChild &getConfig() = 0;
    virtual void destroy() = 0;

};


} // namespace DTF

#endif // IDEVICEDRIVER

