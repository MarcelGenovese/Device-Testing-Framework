#ifndef DTF_DEVICEDRIVER_FILEDRIVER_HPP
#define DTF_DEVICEDRIVER_FILEDRIVER_HPP

#include <QObject>
#include <QMutexLocker>
#include <QScriptValue>
#include <QScriptEngine>
#include <QThread>
#include <QDebug>
#include <QDir>
#include <QFile>
#include "../ConfigChild.hpp"
#include "../IDeviceDriver.hpp"

namespace DTF {
namespace DeviceDriver {

class FileDriver : public QObject, public IDeviceDriver
{
    Q_OBJECT
public:
    explicit FileDriver(ConfigChild config, QObject *parent = 0);
    static IDeviceDriver* create(ConfigChild config)
    {
        return new FileDriver(config);
    }

public slots:
    QScriptValue remove(QString fileName);
    QScriptValue copy(QString sourceFile, QString destinationFile);
    QScriptValue rename(QString sourceFile, QString destinationFile);
    QScriptValue exists(QString fileName);
    QScriptValue listFiles(QString path);
    QScriptValue listDirs(QString path);

signals:

public slots:

    // IDeviceDriver interface
public:
    ConfigChild &getConfig();
    void destroy() {}
    QObject *getQObject();
    void mainLoop();
    QString lastError();

private:
    ConfigChild m_config;
    QMutex m_lock;
    QString m_lastError;
    QString m_path;

    void filter(QString&);
};

} // namespace DeviceDriver
} // namespace DTF

#endif // DTF_DEVICEDRIVER_FILEDRIVER_HPP
