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

void ReportModel::setSerial(QString serial)
{
    setValue(SERIAL, serial);
}

void ReportModel::lock()
{
    setValue(LOCKED, true);
}

void ReportModel::setResult(quint8 result)
{
    setValue(RESULT, result);
}

void ReportModel::setCreated(QDateTime date)
{
    setValue(CREATED, date);
}

void ReportModel::setFinished(QDateTime date)
{
    setValue(FINISHED, date);
}

void ReportModel::setTpl(QString tpl)
{
    setValue(TEMPLATE, tpl);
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

QString ReportModel::serial()
{
    return value(SERIAL).toString();
}

quint8 ReportModel::result()
{
    return value(RESULT).toUInt();
}

QString ReportModel::tpl()
{
    return value(TEMPLATE).toString();
}

} // namespace Model
} // namespace DTF
