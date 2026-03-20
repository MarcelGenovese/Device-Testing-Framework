#ifndef ICONFIGDRIVER_HPP
#define ICONFIGDRIVER_HPP

#include "ConfigChild.hpp"

#include <QString>

namespace DTF
{

class IConfigDriver
{
public:
    typedef  IConfigDriver* (*pCreateConfigDriver)(ConfigChild &config);

    virtual bool load() = 0;
    virtual QString &lastError() = 0;
    virtual ConfigChild &getConfig() =  0;
    virtual void destroy() = 0;
};

} // namespace DTF

#endif // ICONFIGDRIVER_HPP
