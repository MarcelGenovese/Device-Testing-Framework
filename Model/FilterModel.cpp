#include "FilterModel.hpp"

namespace DTF {
namespace Model {

FilterModel::FilterModel()
{
    setId();
    setPriority();
    setLimit();
}

quint32 FilterModel::id()
{
    return value(ID).toUInt();
}

qint16 FilterModel::priority()
{
    return value(PRIORITY).toInt();
}

qint16 FilterModel::limit()
{
    return value(LIMIT).toInt();
}

AccountModel FilterModel::account()
{
    return unserializeFromKey<AccountModel>(ACCOUNT);
}

QString FilterModel::text()
{
    return value(TEXT).toString();
}

QDateTime FilterModel::created()
{
    return value(DATETIME).toDateTime();
}

void FilterModel::setId(quint32 id)
{
    setValue(ID, id);
}

void FilterModel::setPriority(qint16 priority)
{
    setValue(PRIORITY, priority);
}

void FilterModel::setLimit(qint16 limit)
{
    setValue(LIMIT, limit);
}

void FilterModel::setAccount(AccountModel &account)
{
    serializeToKey(ACCOUNT, account);
}

void FilterModel::setText(QString text)
{
    setValue(TEXT, text);
}

void FilterModel::setCreated(QDateTime created)
{
    setValue(DATETIME, created);
}

} // namespace Model
} // namespace DTF

