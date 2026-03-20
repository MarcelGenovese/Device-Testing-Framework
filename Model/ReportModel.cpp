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

void ReportModel::setParams(QMap<QString, QString> params)
{
    QString data;
    foreach(auto key, params.keys()) {
        data += QUrl::toPercentEncoding(key, "", "=;") + "=" +
                QUrl::toPercentEncoding(params[key], "", "=;") + ";";
    }

    setValue(PARAMS, data);
}

void ReportModel::setParamsStr(QString params)
{
    setValue(PARAMS, params);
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

QMap<QString, QString> ReportModel::params()
{
    QMap<QString, QString> params;
    QString data = value(PARAMS).toString();

    auto elements = data.split(QRegExp("\\;"));
    foreach(QString element, elements) {
        QStringList row = element.split(QRegExp("\\="));
        if(row.count() == 2) {
            QString key   = QUrl::fromPercentEncoding(row[0].toStdString().c_str());
            QString value = QUrl::fromPercentEncoding(row[1].toStdString().c_str());
            params[key]   = value;
        } else
            continue;
    }

    return params;
}

QString ReportModel::paramsStr()
{
    return value(PARAMS).toString();
}

} // namespace Model
} // namespace DTF
