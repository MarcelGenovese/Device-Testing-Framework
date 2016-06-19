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

void QmlProvider::signal(QString objectName, QString sig, QString parameter)
{
    Model::InterfaceSignalModel signal;
    signal.setObject(objectName);
    signal.setType(sig);
    signal.setParam(parameter);

    Request::InterfaceSignalRequest* request = new Request::InterfaceSignalRequest(signal);
    CORE->backend()->request(request);
}

void QmlProvider::signal(QString objectName, QString parameter)
{
    signal(objectName, parameter, "default");
}

} // namespace DTF
