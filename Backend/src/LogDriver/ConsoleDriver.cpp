#include "ConsoleDriver.hpp"

#include <QDateTime>
#include <iostream>

namespace DTF {
  namespace LogDriver {

    ConsoleDriver::ConsoleDriver(const ConfigChild& config)
    {
      Q_UNUSED(config)
    }

    void ConsoleDriver::destroy()
    {
      delete this;
    }

    bool ConsoleDriver::log(const QString &msg, ILogDriver::MessagePriority priority,
                            const QMap<QString, QVariant> &params)
    {
      Q_UNUSED(params)

      QString date;
      date = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");

      switch(priority) {
        case ILogDriver::DEBUG:
          std::cout << "[" << date.toStdString() << "] DEBUG: "
                    << msg.toStdString() << std::endl;
          break;

        case ILogDriver::INFO:
          std::cout << "[" << date.toStdString() << "] INFO: "
                    << msg.toStdString() << std::endl;
          break;

        case ILogDriver::WARNING:
          std::cout << "[" << date.toStdString() << "] WARN: "
                    << msg.toStdString() << std::endl;
          break;

        case ILogDriver::ERR:
          std::cerr << "[" << date.toStdString() << "] ERR: "
                    << msg.toStdString() << std::endl;
          break;

        case ILogDriver::FATAL:
          std::cerr << "[" << date.toStdString() << "] FATAL: "
                    << msg.toStdString() << std::endl;
          break;
        }

      return true;
    }

  } // namespace LogDriver
} // namespace DTF

