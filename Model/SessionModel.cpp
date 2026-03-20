#include "SessionModel.hpp"

namespace DTF {
namespace Model {

SessionModel::SessionModel()
    : Model("SessionModel")
{

}

QString SessionModel::token()
{
    return value(TOKEN).toString();
}

AccountModel SessionModel::account()
{
    return unserializeFromKey<AccountModel>(ACCOUNT);
}

QDateTime SessionModel::expire()
{
    return value(TOKEN).toDateTime();
}

bool SessionModel::isMaster()
{
    return value(MASTER).toInt();
}

bool SessionModel::isSlave()
{
    return !value(MASTER).toInt();
}

QString SessionModel::transformUsername()
{
    return value(TRANSFORMUSERNAME).toString();
}

void SessionModel::setToken(const QString &value)
{
    setValue(TOKEN, value);
}

void SessionModel::setAccount(const AccountModel &value)
{
    serializeToKey(ACCOUNT, value);
}

void SessionModel::setExpire(const QDateTime &value)
{
    setValue(EXPIRE, value);
}

void SessionModel::setMaster()
{
    setValue(MASTER, 1);
}

void SessionModel::setSlave()
{
    setValue(MASTER, 0);
}

void SessionModel::setTransformUsername(QString username)
{
    setValue(TRANSFORMUSERNAME, username);
}

} // namespace Model
} // namespace DTF

