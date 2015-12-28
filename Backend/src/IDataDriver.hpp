#ifndef IDATADRIVER
#define IDATADRIVER

#include <QString>

#include "ConfigChild.hpp"

namespace DTF {

class IDataDriver
{

public:
    typedef  IDataDriver* (*pCreateDataDriver)(ConfigChild &config);

    virtual bool getConnection() = 0;
    virtual void destroy() = 0;

    virtual QString lastError() = 0;
};

} // namsepace DTF

#endif // IDATADRIVER
