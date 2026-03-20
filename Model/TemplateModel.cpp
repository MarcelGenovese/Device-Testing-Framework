#include "TemplateModel.hpp"

namespace DTF {
namespace Model {

TemplateModel::TemplateModel()
{

}

quint32 TemplateModel::id()
{
    return value(ID).toUInt();
}

QString TemplateModel::name()
{
    return value(NAME).toString();
}

QString TemplateModel::code()
{
    return value(CODE).toString();
}

QString TemplateModel::version()
{
    return value(VERSION).toString();
}

AccountModel TemplateModel::account()
{
    return unserializeFromKey<AccountModel>(ACCOUNT);
}

QDateTime TemplateModel::created()
{
    return value(CREATED).toDateTime();
}

QDateTime TemplateModel::modified()
{
    return value(MODIFIED).toDateTime();
}

void TemplateModel::setId(quint32 id)
{
    setValue(ID, id);
}

void TemplateModel::setName(QString name)
{
    setValue(NAME, name);
}

void TemplateModel::setCode(QString code)
{
    setValue(CODE, code);
}

void TemplateModel::setVersion(QString version)
{
    setValue(VERSION, version);
}

void TemplateModel::setAccount(AccountModel model)
{
    serializeToKey(ACCOUNT, model);
}

void TemplateModel::setCreated(QDateTime time)
{
    setValue(CREATED, time);
}

void TemplateModel::setModified(QDateTime time)
{
    setValue(MODIFIED, time);
}

} // namespace Model
} // namespace DTF
