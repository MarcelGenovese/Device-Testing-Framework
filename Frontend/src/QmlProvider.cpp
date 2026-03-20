#include "QmlProvider.hpp"
#include <QDebug>
#include "Model/InterfaceSignalModel.hpp"
#include "Request/InterfaceSignalRequest.hpp"
#include "Core.hpp"

namespace DTF {

QmlProvider::QmlProvider(QObject *parent) : QObject(parent)
{

}

void QmlProvider::property(QString objectName, QString property, QString value)
{
    Model::InterfaceSignalModel signal;
    signal.setObject(objectName);
    signal.setType("property");
    signal.setProperty(property);
    signal.setParam(value);

    Request::InterfaceSignalRequest* request = new Request::InterfaceSignalRequest(signal);
    CORE->backend()->request(request);
}

void QmlProvider::signal(QString objectName, QString type, QString parameter)
{
    Model::InterfaceSignalModel signal;
    signal.setObject(objectName);
    signal.setType(type);
    signal.setParam(parameter);

    Request::InterfaceSignalRequest* request = new Request::InterfaceSignalRequest(signal);
    CORE->backend()->request(request);
}

void QmlProvider::signal(QString objectName, QString type)
{
    signal(objectName, type, "");
}

void QmlProvider::signal(QString objectName)
{
    signal(objectName, "default", "");
}

} // namespace DTF
