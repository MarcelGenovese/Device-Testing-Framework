#include "SSHDriver.hpp"
#include "../Core.hpp"
#include <QDebug>

namespace DTF {
namespace DeviceDriver {



SSHDriver::SSHDriver(ConfigChild config, QObject *parent)
    :QObject(parent), m_config(config)
{
    m_ssh = ssh_new();

    m_user = getConfig()["user"].value().toString();
    m_pass = getConfig()["pass"].value().toString();
    m_host = getConfig()["host"].value().toString();
    m_port = getConfig()["port"].value().toUInt();
    m_timeout = getConfig()["timeout"].value().toUInt()*1000;

    ssh_options_set(m_ssh, SSH_OPTIONS_TIMEOUT_USEC, &m_timeout);
    ssh_options_set(m_ssh, SSH_OPTIONS_HOST, m_host.toStdString().c_str());
    ssh_options_set(m_ssh, SSH_OPTIONS_USER, m_user.toStdString().c_str());
    ssh_options_set(m_ssh, SSH_OPTIONS_PORT, &m_port);

#ifdef QT_DEBUG
    int verbosity = SSH_LOG_PROTOCOL;
    ssh_options_set(m_ssh, SSH_OPTIONS_LOG_VERBOSITY, &verbosity);
#endif

}

ConfigChild &SSHDriver::getConfig()
{
    return m_config;
}

void SSHDriver::destroy()
{
    if(m_ssh)
        ssh_free(m_ssh);
    delete this;
}

QObject *SSHDriver::getQObject()
{
    return this;
}

void SSHDriver::mainLoop()
{
    QMutexLocker lock(&m_lock);
    QThread::sleep(1);
}

QString SSHDriver::lastError()
{
    QString error = m_lastError;
    m_lastError.clear();
    return error;
}

bool SSHDriver::isConnected()
{
    qDebug() << "Not implemented yet";
    return false;
}

QScriptValue SSHDriver::exec(QScriptValue cmd)
{
    qDebug() << "Not implemented yet";
    return QScriptValue();
}

} // namespace DeviceDriver
} // namespace DTF

