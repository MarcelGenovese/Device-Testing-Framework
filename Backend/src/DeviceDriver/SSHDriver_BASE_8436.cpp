#include "SSHDriver.hpp"
#include "../Core.hpp"
#include <QDebug>

namespace DTF {
namespace DeviceDriver {



SSHDriver::SSHDriver(ConfigChild config, QObject *parent)
    :QObject(parent), m_config(config)
{
    m_ssh = ssh_new();
    disconnect(); // Reset and init m_ssh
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

        if(!ssh_is_connected(m_ssh) && !connect()) {qDebug() << "connection error" << m_lastError;
            continue;
        }

        // Try to open channel here with timeout
        ssh_set_blocking(m_ssh, 0);
        startTimer();
        int rc;
        ssh_channel channel = ssh_channel_new(m_ssh);
qDebug() << "opening channel now ...";
        while(!timeoutOccured()) {qDebug() << "loop";
            rc = ssh_channel_open_session(channel);

            if(rc != SSH_AGAIN) {
                break;
            }

            QCoreApplication::processEvents();
            QThread::msleep(10);
        }
        ssh_set_blocking(m_ssh, 1);
        stopTimer();

        if(rc != SSH_OK) {qDebug() << "error opening channel";
            ssh_channel_close(channel);
            ssh_channel_free(channel);
            m_lastError = ssh_get_error(m_ssh);
            disconnect();
            continue;
        }

        // Execute statement here!!
        rc = ssh_channel_request_exec(channel, cmd.toStdString().c_str());
        if(rc != SSH_OK) {qDebug() << "error executing statement";
           m_lastError = ssh_get_error(m_ssh);
           ssh_channel_send_eof(channel);
           ssh_channel_close(channel);
           ssh_channel_free(channel);
           continue;
        }


        ///Read bytes here
        char buffer[512];
        int nbytes;
        nbytes = ssh_channel_read(channel, buffer, sizeof(buffer), 0);
        while (nbytes > 0 && nbytes < 512)
        {
          if (write(1, buffer, nbytes) != (unsigned int) nbytes)
          {
              m_lastError = ssh_get_error(m_ssh);
              ssh_channel_send_eof(channel);
              ssh_channel_close(channel);
              ssh_channel_free(channel);
              continue;
          }
          nbytes = ssh_channel_read(channel, buffer, sizeof(buffer), 0);
        }

        if (nbytes < 0)
        {
            m_lastError = ssh_get_error(m_ssh);
            ssh_channel_send_eof(channel);
            ssh_channel_close(channel);
            ssh_channel_free(channel);
            continue;
        }

        ssh_channel_send_eof(channel);
        ssh_channel_close(channel);
        ssh_channel_free(channel);

        return QString(buffer).trimmed().left(nbytes-2);
    }

    qDebug() << "Error executing. For loop exited.";
    if(ssh_is_connected(m_ssh)) {
       disconnect();
    }

    return false;
}

void SSHDriver::startTimer()
{
    m_timerRunning = true;
    m_timedout = false;
    QTimer::singleShot(m_timeout/1000, this, &SSHDriver::timedout);
}

void SSHDriver::stopTimer()
{
    m_timedout     = false;
    m_timerRunning = false;
}

void SSHDriver::timedout()
{
    if(m_timerRunning) {
        qDebug() << "timedout";
        m_timedout = true;
    }
}

bool SSHDriver::connect()
{
    /*int rc;
    startTimer();
    while(!m_timedout) {qDebug() << "connect loop";
        rc = ssh_connect(m_ssh);

        if(rc != SSH_AGAIN) {
            break;
        }

        QCoreApplication::processEvents();
    }
    ssh_set_blocking(m_ssh, 1);*/

    int rc = ssh_connect(m_ssh);
    if(rc == SSH_OK) {
        rc = ssh_userauth_password(m_ssh, NULL, m_pass.toStdString().c_str());
        if(rc == SSH_OK) {
            return true;
        } else {
            disconnect();
        }
    }

    m_lastError = ssh_get_error(m_ssh);

    if(ssh_is_connected(m_ssh))
       disconnect();

    return false;
}

void SSHDriver::disconnect()
{
    qDebug() << "disconnect";
    ssh_disconnect(m_ssh);

    ssh_free(m_ssh);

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
}

bool SSHDriver::timeoutOccured()
{
    if(m_timerRunning && m_timedout) {
        stopTimer();
        return true;
    }

    return false;
}

} // namespace DeviceDriver
} // namespace DTF

