#ifndef DTF_LOGDRIVER_NET_HPP
#define DTF_LOGDRIVER_NET_HPP

#include "../ILogDriver.hpp"

namespace DTF {
namespace LogDriver {

class Net : public ILogDriver
{
public:
    Net(const ConfigChild& config);
    virtual ~Net() {}

    static ILogDriver *create(const ConfigChild& config) {
        return new Net(config);
    }
    // ILogDriver interface
public:
    bool log(const QString &msg, MessagePriority priority, const QMap<QString, QVariant> &params);
    void destroy();
};

} // namespace LogDriver
} // namespace DTF

#endif // DTF_LOGDRIVER_NET_HPP
