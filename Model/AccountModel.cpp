#include "AccountModel.hpp"
#include <QCryptographicHash>

#ifdef QT_DEBUG
#include <QDebug>
#endif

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

void AccountModel::setPasswordByCleartext(const QString &value)
{
    QVariant password = this->value(USERNAME).toString() + value;
    password = QCryptographicHash::hash(password.toByteArray(),
                                    QCryptographicHash::Sha3_512);

    setValue(PASSWORD, password.toByteArray().toHex());
}

bool AccountModel::hashMatchPassword(const QString &hash)
{
    QVariant password = hash + this->value(SALT).toString();
    password = QCryptographicHash::hash(password.toByteArray(),
                                    QCryptographicHash::Sha3_512);

    if(password.toByteArray().toHex() == this->password()) {
        return true;
    }

    return false;
}

void AccountModel::setPasswordByHash(QString hash)
{
    QVariant password = hash + this->value(SALT).toString();
    password = QCryptographicHash::hash(password.toByteArray(),
                                    QCryptographicHash::Sha3_512);

    setPassword(password.toByteArray().toHex());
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

RoleModel AccountModel::role()
{
    return unserializeFromKey<RoleModel>(ROLE);
}

void AccountModel::setRole(const RoleModel &role)
{
    serializeToKey(ROLE, role);
}

QString AccountModel::salt()
{
    return value(SALT).toString();
}

void AccountModel::setSalt(const QString &value)
{
    setValue(SALT, value);
}

QString AccountModel::firstName()
{
    return value(FIRSTNAME).toString();
}

void AccountModel::setFirstName(const QString &value)
{
    setValue(FIRSTNAME, value);
}

} // namespace Model
} // namespace DTF

