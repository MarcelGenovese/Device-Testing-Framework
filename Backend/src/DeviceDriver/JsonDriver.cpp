#include "JsonDriver.hpp"
#include <QJsonDocument>
#include <QNetworkAccessManager>
#include <QEventLoop>
#include <QNetworkRequest>
#include <QNetworkReply>
#include "../Core.hpp"
#include <QScriptValueIterator>

namespace DTF {
namespace DeviceDriver {

/*
 * QNetworkAccessManager manager;
QNetworkReply *response = manager.get(QNetworkRequest(QUrl(url)));
QEventLoop event;
connect(response,SIGNAL(finished()),&event,SLOT(quit()));
event.exec();
QString html = response->readAll(); // Source should be stored here
*/

JsonDriver::JsonDriver(ConfigChild config, QObject* parent) : QObject(parent)
{
    m_config = config;
    m_timeout = config["timeout"].value().toUInt();
    if(!m_timeout) m_timeout = 3000;
}

QScriptValue JsonDriver::get(QString url)
{
    QNetworkAccessManager manager;
    QNetworkReply *response = manager.get(QNetworkRequest(QUrl(url)));
    QEventLoop event;
    QTimer timeout;
    connect(&timeout, &QTimer::timeout, &event, &QEventLoop::quit);
    connect(response, &QNetworkReply::finished, &event, &QEventLoop::quit);
    timeout.singleShot(m_timeout, &event, &QEventLoop::quit);
    event.exec();


    if(response->error() == QNetworkReply::NetworkError::NoError) {
        if(!response->isFinished()) {
            // Timeout occurred
            response->abort();
            m_lastError = QString("Request timeout") + " (" + QString::number(m_timeout) + "ms)";
            return false;
        }

        return QString(response->readAll());
    }

    m_lastError = response->errorString();
    return false;
}

QScriptValue JsonDriver::del(QString url)
{
    QNetworkAccessManager manager;
    QNetworkReply *response = manager.deleteResource(QNetworkRequest(QUrl(url)));
    QEventLoop event;
    QTimer timeout;
    connect(&timeout, &QTimer::timeout, &event, &QEventLoop::quit);
    connect(response, &QNetworkReply::finished, &event, &QEventLoop::quit);
    timeout.singleShot(m_timeout, &event, &QEventLoop::quit);
    event.exec();

    if(response->error() == QNetworkReply::NetworkError::NoError) {
        if(!response->isFinished()) {
            // Timeout occurred
            response->abort();
            m_lastError = QString("Request timeout") + " (" + QString::number(m_timeout) + "ms)";
            return false;
        }

        return QString(response->readAll());
    }

    m_lastError = response->errorString();
    return false;
}

QScriptValue JsonDriver::post(QString url, QString postData)
{
    QByteArray postByte;
    postByte.append(postData.toLatin1());
#ifdef QT_DEBUG
    qDebug() << QString("POST STRING: ") << postData;
#endif

    QNetworkAccessManager manager;
    QNetworkRequest request;
    request.setUrl((QUrl(url)));
    request.setHeader(QNetworkRequest::KnownHeaders::ContentTypeHeader, "application/x-www-form-urlencoded");
    QNetworkReply *response = manager.post(request, postByte);
    QEventLoop event;
    QTimer timeout;
    connect(&timeout, &QTimer::timeout, &event, &QEventLoop::quit);
    connect(response, &QNetworkReply::finished, &event, &QEventLoop::quit);
    timeout.singleShot(3000, &event, &QEventLoop::quit);
    timeout.singleShot(m_timeout, &event, &QEventLoop::quit);
    event.exec();

    if(response->error() == QNetworkReply::NetworkError::NoError) {
        if(!response->isFinished()) {
            // Timeout occurred
            response->abort();
            m_lastError = QString("Request timeout") + " (" + QString::number(m_timeout) + "ms)";
            return false;
        }

        return QString(response->readAll());
    }

    m_lastError = response->errorString();
    return false;
}

QScriptValue JsonDriver::put(QString url, QString postData)
{
    QByteArray postByte;
    postByte.append(postData.toLatin1());
#ifdef QT_DEBUG
    qDebug() << "PUT STRING: " << postData;
#endif

    QNetworkAccessManager manager;
    QNetworkRequest request;
    request.setUrl((QUrl(url)));
    request.setHeader(QNetworkRequest::KnownHeaders::ContentTypeHeader, "application/x-www-form-urlencoded");
    QNetworkReply *response = manager.put(request, postByte);
    QEventLoop event;
    QTimer timeout;
    connect(&timeout, &QTimer::timeout, &event, &QEventLoop::quit);
    connect(response, &QNetworkReply::finished, &event, &QEventLoop::quit);
    timeout.singleShot(m_timeout, &event, &QEventLoop::quit);
    event.exec();

    if(response->error() == QNetworkReply::NetworkError::NoError) {
        if(!response->isFinished()) {
            // Timeout occurred
            response->abort();
            m_lastError = QString("Request timeout") + " (" + QString::number(m_timeout) + "ms)";
            return false;
        }

        return QString(response->readAll());
    }

    m_lastError = response->errorString();
    return false;
}

ConfigChild &JsonDriver::getConfig()
{
    return m_config;
}

void JsonDriver::destroy()
{
    delete this;
}

QObject *JsonDriver::getQObject()
{
    return this;
}

void JsonDriver::mainLoop()
{
    QMutexLocker lock(&m_lock);
    QThread::sleep(1);
}

QScriptValue JsonDriver::lastError()
{
    return QScriptValue(m_lastError);
}

} // namespace DeviceDriver
} // namespace DTF
