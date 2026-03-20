#include "InterfaceModel.hpp"

namespace DTF {
namespace Model {

InterfaceModel::InterfaceModel()
{

}

void InterfaceModel::setId(quint32 id)
{
    setValue(ID, id);
}

void InterfaceModel::setTitle(QString title)
{
    setValue(TITLE, title);
}

void InterfaceModel::setVersion(QString version)
{
    setValue(VERSION, version);
}

void InterfaceModel::setCode(QString code)
{
    setValue(CODE, code.toLatin1());
}

void InterfaceModel::setAccount(AccountModel account)
{
    serializeToKey(ACCOUNT, account);
}

void InterfaceModel::setCreated(QDateTime date)
{
    setValue(CREATED, date);
}

void InterfaceModel::setModified(QDateTime date)
{
    setValue(MODIFIED, date);
}

quint32 InterfaceModel::id()
{
    return value(ID).toUInt();
}

QString InterfaceModel::title()
{
    return value(TITLE).toString();
}

QString InterfaceModel::version()
{
    return value(VERSION).toString();
}

QString InterfaceModel::code()
{
    return value(CODE).toString();
}

AccountModel InterfaceModel::account()
{
    return unserializeFromKey<AccountModel>(ACCOUNT);
}

QDateTime InterfaceModel::created()
{
    return value(CREATED).toDateTime();
}

QDateTime InterfaceModel::modified()
{
    return value(MODIFIED).toDateTime();
}

} // namespace Model
} // namespace DTF
