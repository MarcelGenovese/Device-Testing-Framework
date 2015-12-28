#ifndef DTF_LOGDRIVER_CONSOLEDRIVER_HPP
#define DTF_LOGDRIVER_CONSOLEDRIVER_HPP

#include <QVariant>

#include "../ILogDriver.hpp"
#include "../ConfigChild.hpp"

namespace DTF {
  namespace LogDriver {

    class ConsoleDriver
        : public ILogDriver
    {
    public:
      ConsoleDriver(const ConfigChild& config);
      virtual ~ConsoleDriver() {}

      static ILogDriver *create(const ConfigChild& config) {
        return new ConsoleDriver(config);
      }

      // ILogDriver interface
    public:
      bool log(const QString &msg, ILogDriver::MessagePriority priority,
               const QMap<QString, QVariant> &params);
      void destroy();
    };

  } // namespace LogDriver
} // namespace DTF

#endif // DTF_LOGDRIVER_CONSOLEDRIVER_HPP
