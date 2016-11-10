#include "JsonDriver.hpp"
#include <QJsonDocument>
#include <QNetworkAccessManager>
#include <QEventLoop>
#include <QNetworkReply>
#include "../Core.hpp"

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

QScriptValue JsonDriver::getUrl(QString url)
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
