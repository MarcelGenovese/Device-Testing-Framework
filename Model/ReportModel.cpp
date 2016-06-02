#include "ReportModel.hpp"

namespace DTF {
namespace Model {

ReportModel::ReportModel()
{

}

void ReportModel::setId(quint32 id)
{
    setValue(ID, id);
}

void ReportModel::setTitle(QString title)
{
    setValue(TITLE, title);
}

void ReportModel::setDescription(QString description)
{
    setValue(DESCRIPTION, description);
}

void ReportModel::setAccount(AccountModel account)
{
    serializeToKey(ACCOUNT, account);
}

quint32 ReportModel::id()
{
    return value(ID).toUInt();
}

QString ReportModel::title()
{
    return value(TITLE).toString();
}

QString ReportModel::description()
{
    return value(DESCRIPTION).toString();
}

AccountModel ReportModel::account()
{
    return unserializeFromKey<AccountModel>(ACCOUNT);
}

bool ReportModel::isLocked()
{
    if(value(LOCKED).toBool()) return true;

    return false;
}

QDateTime ReportModel::created()
{
    return value(CREATED).toDateTime();
}

QDateTime ReportModel::finished()
{
    return value(FINISHED).toDateTime();
}

} // namespace Model
} // namespace DTF
