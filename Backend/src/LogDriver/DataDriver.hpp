#ifndef DTF_LOGDRIVER_DATADRIVER_HPP
#define DTF_LOGDRIVER_DATADRIVER_HPP

#include "../ILogDriver.hpp"
#include "../ConfigChild.hpp"

namespace DTF {
namespace LogDriver {

class DataDriver : public ILogDriver
{
public:

    DataDriver(const ConfigChild& config);
    virtual ~DataDriver() {}

    static ILogDriver *create(const ConfigChild& config) {
      return new DataDriver(config);
    }

    bool log(const QString &msg, MessagePriority priority, const QMap<QString, QVariant> &params);
    void destroy();
};

} // namespace LogDriver
} // namespace DTF

#endif // DTF_LOGDRIVER_DATADRIVER_HPP
