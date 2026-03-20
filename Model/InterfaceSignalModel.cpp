#include "InterfaceSignalModel.hpp"

namespace DTF {
namespace Model {

InterfaceSignalModel::InterfaceSignalModel()
{

}

void InterfaceSignalModel::setType(QString type)
{
    setValue(TYPE, type);
}

void InterfaceSignalModel::setObject(QString object)
{
    setValue(OBJECT, object);
}

void InterfaceSignalModel::setParam(QVariant param)
{
    setValue(PARAM, param);
}

void InterfaceSignalModel::setProperty(QString value)
{
    setValue(PROPERTY, value);
}

void InterfaceSignalModel::setTime(QDateTime time)
{
    setValue(DATETIME, time);
}

QString InterfaceSignalModel::type()
{
    return value(TYPE).toString();
}

QString InterfaceSignalModel::object()
{
    return value(OBJECT).toString();
}

QVariant InterfaceSignalModel::param()
{
    return value(PARAM);
}

QString InterfaceSignalModel::property()
{
    return value(PROPERTY).toString();
}

QDateTime InterfaceSignalModel::time()
{
    return value(DATETIME).toDateTime();
}

} // namespace Model
} // namespace DTF
