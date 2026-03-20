#ifndef DTF_CONFIGDRIVER_XMLDRIVER_HPP
#define DTF_CONFIGDRIVER_XMLDRIVER_HPP

#include "../ConfigChild.hpp"
#include "../IConfigDriver.hpp"

namespace DTF {
namespace ConfigDriver {

class XMLDriver
        : public IConfigDriver
{
public:
    static IConfigDriver* create(ConfigChild &config)
    {
        return new XMLDriver(config);
    }

    explicit XMLDriver(ConfigChild &ConfigChild);
    virtual ~XMLDriver() {}

    ConfigChild &getConfig();
    void destroy();

    bool load();
    QString &lastError();

private:
    ConfigChild m_config;
    QString m_lastError;
};

} // namespace ConfigDriver
} // namespace DTF

#endif // DTF_CONFIGDRIVER_XMLDRIVER_HPP
