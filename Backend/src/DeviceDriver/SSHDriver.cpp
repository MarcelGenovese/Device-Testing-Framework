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
    m_retry = getConfig()["retry"].value().toUInt();
    m_wait = getConfig()["wait"].value().toUInt();
    m_timeout = getConfig()["timeout"].value().toUInt()*1000;

    ssh_options_set(m_ssh, SSH_OPTIONS_TIMEOUT_USEC, &m_timeout);
    ssh_options_set(m_ssh, SSH_OPTIONS_HOST, m_host.toStdString().c_str());
    ssh_options_set(m_ssh, SSH_OPTIONS_USER, m_user.toStdString().c_str());
    ssh_options_set(m_ssh, SSH_OPTIONS_PORT, &m_port);

#ifdef QT_DEBUG
    int verbosity = SSH_LOG_PROTOCOL;
    ssh_options_set(m_ssh, SSH_OPTIONS_LOG_VERBOSITY, &verbosity);
#endif

    if(!connect()) {
        CORE->log().error("Cannot connect to " + m_host + ":" + QString::number(m_port));
    }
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

QScriptValue SSHDriver::exec(QString cmd)
{
    QMutexLocker lock(&m_lock);

    for(int i = 0; i <= m_retry; i++) {qDebug() << "enter loop";

        if(!m_connected && !connect()) {qDebug() << "connection error" << m_lastError;
            m_lastError = ssh_get_error(m_ssh);
            continue;
        }

        // Try to open channel here with timeout
        ssh_set_blocking(m_ssh, 0);
        startTimer();
        int rc;
        ssh_channel channel = ssh_channel_new(m_ssh);
qDebug() << "opening channel now ...";
        while(!m_timedout) {qDebug() << "loop";
            rc = ssh_channel_open_session(channel);

            if(rc != SSH_AGAIN) {
                break;
            }

            QCoreApplication::processEvents();
            QThread::msleep(100);
        }
        ssh_set_blocking(m_ssh, 1);

        if(rc != SSH_OK) {qDebug() << "error opening channel";
            ssh_channel_close(channel);
            ssh_channel_free(channel);
            m_lastError = ssh_get_error(m_ssh);
            disconnect();
            continue;
        }

        // Execute statement here!!
        qDebug() << "open channel ok";
        ssh_channel_send_eof(channel);
        ssh_channel_close(channel);
        ssh_channel_free(channel);
        return true;
    }

    qDebug() << "Error executing. For loop exited.";
    if(m_connected) {
       disconnect();
    }
    return false;
}

void SSHDriver::startTimer()
{
    m_timedout = false;
    QTimer::singleShot(m_timedout, this, &SSHDriver::timedout);
}

void SSHDriver::timedout()
{qDebug() << "timedout";
    m_timedout = true;
}

bool SSHDriver::connect()
{
    int rc = ssh_connect(m_ssh);
    if(rc == SSH_OK) {
        rc = ssh_userauth_password(m_ssh, NULL, m_pass.toStdString().c_str());
        if(rc == SSH_OK) {
            m_connected = true;
            return true;
        }
    }

    m_lastError = ssh_get_error(m_ssh);

    return false;
}

void SSHDriver::disconnect()
{
    ssh_disconnect(m_ssh);
    m_connected = false;
}

} // namespace DeviceDriver
} // namespace DTF

