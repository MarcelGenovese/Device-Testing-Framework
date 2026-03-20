#include "RoleModel.hpp"

namespace DTF {
namespace Model {

RoleModel::RoleModel()
    : Model("RoleModel")
{

}

quint8 RoleModel::id()
{
    return value(ID).toUInt();
}

QString RoleModel::name()
{
    return value(NAME).toString();
}

QString RoleModel::text()
{
    return value(TEXT).toString();
}

quint8 RoleModel::child()
{
    //return unserializeFromKey<QList<RoleModel>>(CHILD);
    return value(CHILD).toUInt();
}

void RoleModel::setId(quint8 value)
{
    setValue(ID, value);
}

void RoleModel::setName(const QString &value)
{
    setValue(NAME, value);
}

void RoleModel::setText(const QString &value)
{
    setValue(TEXT, value);
}

void RoleModel::setChild(quint8 value)
{
    setValue(CHILD, value);
}

} // namespace Model
} // namespace DTF

