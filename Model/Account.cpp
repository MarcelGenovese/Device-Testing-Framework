#include "Account.hpp"

namespace DTF {
namespace Model {

Account::Account()
    : Model("Account")
{

}
quint32 Account::id()
{
    return value(ID).toUInt();
}

void Account::setId(const quint32 &value)
{
    setValue(ID, value);
}
QString Account::username()
{
    return value(USERNAME).toString();
}

void Account::setUsername(const QString &value)
{
    setValue(USERNAME, value);
}


QString Account::password()
{
    return value(PASSWORD).toString();
}

void Account::setPassword(const QString &value)
{
    setValue(PASSWORD, value);
}


QString Account::lastName()
{
    return value(LASTNAME).toString();
}

void Account::setLastName(const QString &value)
{
    setValue(LASTNAME, value);
}
QString Account::initials()
{
    return value(INITIALS).toString();
}

void Account::setInitials(const QString &value)
{
    setValue(INITIALS, value);
}
QDateTime Account::created()
{
    return value(CREATED).toDateTime();
}

void Account::setCreated(const QDateTime &value)
{
    setValue(CREATED, value);
}
QDateTime Account::modified()
{
    return value(MODIFIED).toDateTime();
}

void Account::setModified(const QDateTime &value)
{
    setValue(MODIFIED, value);
}
QDateTime Account::lastLogin()
{
    return value(LASTLOGIN).toDateTime();
}

void Account::setLastLogin(const QDateTime &value)
{
    setValue(LASTLOGIN, value);
}
QString Account::loginIp()
{
    return value(LOGINIP).toString();
}

void Account::setLoginIp(const QString &value)
{
    setValue(LOGINIP, value);
}

} // namespace Model
} // namespace DTF

