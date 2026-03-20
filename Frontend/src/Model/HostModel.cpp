#include "HostModel.hpp"

namespace DTF {
namespace Model {

HostModel::HostModel()
    : Model("HostModel")
{

}

QString HostModel::name()
{
    return value(NAME).toString();
}

void HostModel::setName(const QString &value)
{
    setValue(NAME, value);
}

QString HostModel::host()
{
    return value(HOST).toString();
}

void HostModel::setHost(const QString &value)
{
    setValue(HOST, value);
}

quint16 HostModel::port()
{
    return value(PORT).toUInt();
}

void HostModel::setPort(const quint16 &value)
{
    setValue(PORT, value);
}

} // namespace Model
} // namespace DTF

