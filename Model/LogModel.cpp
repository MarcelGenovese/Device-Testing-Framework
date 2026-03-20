#include "LogModel.hpp"

namespace DTF {
namespace Model {

LogModel::LogModel()
    : Model("LogModel")
{

}

quint32 LogModel::id()
{
    return value(ID).toUInt();
}

quint8 LogModel::priority()
{
    return value(PRIORITY).toUInt();
}

QDateTime LogModel::created()
{
    return value(CREATED).toDateTime();
}

QString LogModel::text()
{
    return value(TEXT).toString();
}

AccountModel LogModel::account()
{
    return unserializeFromKey<AccountModel>(ACCOUNT);
}

void LogModel::setId(quint32 value)
{
    setValue(ID, value);
}

void LogModel::setPriority(quint8 value)
{
    setValue(PRIORITY, value);
}

void LogModel::setCreated(const QDateTime &value)
{
    setValue(CREATED, value);
}

void LogModel::setText(const QString &value)
{
    setValue(TEXT, value);
}

void LogModel::setAccount(const AccountModel &value)
{
    serializeToKey(ACCOUNT, value);
}

} // namespace Model
} // namespace DTF

