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

QList<RoleModel> RoleModel::child()
{
    return unserializeFromKey<QList<RoleModel>>(CHILD);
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

void RoleModel::setChild(QList<RoleModel> &value)
{
    serializeToKey(CHILD, value);
}

} // namespace Model
} // namespace DTF

