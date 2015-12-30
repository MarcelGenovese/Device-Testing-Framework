#include "AccountModel.hpp"

namespace DTF {
namespace Model {

AccountModel::AccountModel()
    : Model("AccountModel")
{

}
quint32 AccountModel::id()
{
    return value(ID).toUInt();
}

void AccountModel::setId(const quint32 &value)
{
    setValue(ID, value);
}
QString AccountModel::username()
{
    return value(USERNAME).toString();
}

void AccountModel::setUsername(const QString &value)
{
    setValue(USERNAME, value);
}


QString AccountModel::password()
{
    return value(PASSWORD).toString();
}

void AccountModel::setPassword(const QString &value)
{
    setValue(PASSWORD, value);
}


QString AccountModel::lastName()
{
    return value(LASTNAME).toString();
}

void AccountModel::setLastName(const QString &value)
{
    setValue(LASTNAME, value);
}
QString AccountModel::initials()
{
    return value(INITIALS).toString();
}

void AccountModel::setInitials(const QString &value)
{
    setValue(INITIALS, value);
}
QDateTime AccountModel::created()
{
    return value(CREATED).toDateTime();
}

void AccountModel::setCreated(const QDateTime &value)
{
    setValue(CREATED, value);
}
QDateTime AccountModel::modified()
{
    return value(MODIFIED).toDateTime();
}

void AccountModel::setModified(const QDateTime &value)
{
    setValue(MODIFIED, value);
}
QDateTime AccountModel::lastLogin()
{
    return value(LASTLOGIN).toDateTime();
}

void AccountModel::setLastLogin(const QDateTime &value)
{
    setValue(LASTLOGIN, value);
}
QString AccountModel::loginIp()
{
    return value(LOGINIP).toString();
}

void AccountModel::setLoginIp(const QString &value)
{
    setValue(LOGINIP, value);
}

} // namespace Model
} // namespace DTF

