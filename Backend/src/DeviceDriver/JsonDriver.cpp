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
}

QScriptValue JsonDriver::get(QString url)
{
    QNetworkAccessManager manager;
    QNetworkReply *response = manager.get(QNetworkRequest(QUrl(url)));
    QEventLoop event;
    connect(response, &QNetworkReply::finished, &event, &QEventLoop::quit);
    event.exec();

    if(response->error() == QNetworkReply::NetworkError::NoError) {
        return QString(response->readAll());
    }

    m_lastError = response->errorString();
    return false;
}

QScriptValue JsonDriver::post(QString url, QScriptValue postData)
{
    QByteArray postByte;
#ifdef QT_DEBUG
    QString postString = "";
    QScriptValueIterator itrd(postData);
    while(itrd.hasNext())
    {
        itrd.next();
        postString += itrd.name().toLatin1() + "=" + QString(qscriptvalue_cast<QString>(itrd.value())).toLatin1();

        if(itrd.hasNext()) postString += "&";
    }
    qDebug() << "POST STRING: " << postString;
#endif
    QScriptValueIterator itr(postData);
    while(itr.hasNext())
    {
        itr.next();
        postByte.append(itr.name().toLatin1());
        postByte.append("=");
        postByte.append(QString(qscriptvalue_cast<QString>(itr.value())).toLatin1());

        if(itr.hasNext()) postByte.append("&");
    }
    QNetworkAccessManager manager;
    QNetworkRequest request;
    request.setUrl((QUrl(url)));
    request.setHeader(QNetworkRequest::KnownHeaders::ContentTypeHeader, "application/x-www-form-urlencoded");
    QNetworkReply *response = manager.post(request, postByte);
    QEventLoop event;
    connect(response, &QNetworkReply::finished, &event, &QEventLoop::quit);
    event.exec();

    if(response->error() == QNetworkReply::NetworkError::NoError) {
        return QString(response->readAll());
    }

    m_lastError = response->errorString();
    return false;
}

QScriptValue JsonDriver::put(QString url, QScriptValue postData)
{
    QByteArray postByte;
#ifdef QT_DEBUG
    QString postString = "";
    QScriptValueIterator itrd(postData);
    while(itrd.hasNext())
    {
        itrd.next();
        postString += itrd.name().toLatin1() + "=" + QString(qscriptvalue_cast<QString>(itrd.value())).toLatin1();

        if(itrd.hasNext()) postString += "&";
    }
    qDebug() << "PUT STRING: " << postString;
#endif
    QScriptValueIterator itr(postData);
    while(itr.hasNext())
    {
        itr.next();
        postByte.append(itr.name().toLatin1());
        postByte.append("=");
        postByte.append(QString(qscriptvalue_cast<QString>(itr.value())).toLatin1());

        if(itr.hasNext()) postByte.append("&");
    }
    QNetworkAccessManager manager;
    QNetworkRequest request;
    request.setUrl((QUrl(url)));
    request.setHeader(QNetworkRequest::KnownHeaders::ContentTypeHeader, "application/x-www-form-urlencoded");
    QNetworkReply *response = manager.put(request, postByte);
    QEventLoop event;
    connect(response, &QNetworkReply::finished, &event, &QEventLoop::quit);
    event.exec();

    if(response->error() == QNetworkReply::NetworkError::NoError) {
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
