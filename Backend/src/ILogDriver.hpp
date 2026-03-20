#ifndef ILOGDRIVER
#define ILOGDRIVER

#include <QString>
#include <QMap>

#include "ConfigChild.hpp"

namespace DTF
{

class ILogDriver
{
public:

  enum MessagePriority {
    DEBUG,
    INFO,
    WARNING,
    ERR,
    FATAL
  };

  typedef  ILogDriver* (*pCreateLogDriver)(const ConfigChild&);
  virtual bool log(const QString &msg, MessagePriority priority,
                   const QMap<QString, QVariant> &params) = 0;

  virtual void destroy() = 0;

};

} // namespace DTF

#endif // ILOGDRIVER

