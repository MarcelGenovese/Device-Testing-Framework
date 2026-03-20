#ifndef DTF_LOG_HPP
#define DTF_LOG_HPP

#include <QObject>
#include <QString>
#include <QList>
#include <QMap>
#include <QVariant>
#include <QMutex>

#include "ILogDriver.hpp"
#include "ConfigChild.hpp"

namespace DTF {

class Log
        : public QObject
{
    Q_OBJECT
public:
    Log(QObject *parent = 0);
    ~Log();
    Log& operator<<(const QString);

    void log(const QString &msg,
             ILogDriver::MessagePriority priority = ILogDriver::INFO,
             const QMap<QString, QVariant> *params = 0);
#ifdef QT_DEBUG
    void debug(const QString &msg, const QMap<QString, QVariant> *params = 0);
#endif
    void info(const QString &msg, const QMap<QString, QVariant> *params = 0);
    void warning(const QString &msg, const QMap<QString, QVariant> *params = 0);
    void error(const QString &msg, const QMap<QString, QVariant> *params = 0);
    void fatal(const QString &msg, const QMap<QString, QVariant> *params = 0);

    bool loadDriver(QString driver, const ConfigChild& config);
    bool loadDrivers(ConfigChild &config);

    QString lastError();

signals:
    void fatalRaised(int returnCode);

private:
    QMap<QString, ILogDriver*> m_loadedDrivers;
    QMutex m_mutex;
    QMap<QString, ILogDriver::pCreateLogDriver> m_createFunctions;
    void registerDriver(QString driver, ILogDriver::pCreateLogDriver pCreate);
    QMap<QString, ILogDriver*> m_drivers;
    bool driverRegistered(QString driver);
    QString m_lastError;
};

} // namespace DTF

#endif // DTF_LOG_HPP
