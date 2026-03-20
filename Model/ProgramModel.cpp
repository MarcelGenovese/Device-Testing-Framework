#include "ProgramModel.hpp"

namespace DTF {
namespace Model {

ProgramModel::ProgramModel()
    : Model("ProgramModel")
{

}

void ProgramModel::setCreated(const QDateTime &value)
{
    setValue(CREATED, value);
}
QDateTime ProgramModel::modified()
{
    return value(MODIFIED).toDateTime();
}

QDateTime ProgramModel::created()
{
    return value(CREATED).toDateTime();
}

void ProgramModel::setModified(const QDateTime &value)
{
    setValue(MODIFIED, value);
}

quint32 ProgramModel::id()
{
    return value(ID).toUInt();
}

QString ProgramModel::name()
{
    return value(NAME).toString();
}

QString ProgramModel::text()
{
    return value(TEXT).toString();
}

AccountModel ProgramModel::account()
{
    return unserializeFromKey<AccountModel>(ACCOUNT);
}

bool ProgramModel::isModule()
{
    return value(MODULE).toInt();
}

QString ProgramModel::code()
{
    return value(CODE).toString();
}

void ProgramModel::setId(quint32 value)
{
    setValue(ID, value);
}

void ProgramModel::setName(const QString &value)
{
    setValue(NAME, value);
}

void ProgramModel::setText(const QString &value)
{
    setValue(TEXT, value);
}

void ProgramModel::setAccount(const AccountModel &value)
{
    serializeToKey(ACCOUNT, value);
}

void ProgramModel::setCode(const QString &value)
{
    setValue(CODE, value);
}

void ProgramModel::setModule()
{
    setValue(MODULE, 1);
}

void ProgramModel::setProgram()
{
    setValue(MODULE, 0);
}

void ProgramModel::setVersion(quint16 version)
{
    setValue(VERSION, version);
}

quint16 ProgramModel::version()
{
    return value(VERSION).toInt();
}

void ProgramModel::enableAutoload()
{
    setValue(AUTOLOAD, 1);
}

void ProgramModel::disableAutoload()
{
    setValue(AUTOLOAD, 0);
}

quint8 ProgramModel::autoload()
{
    return value(AUTOLOAD).toBool();
}

void ProgramModel::setAutoload(bool enable)
{
    setValue(AUTOLOAD, enable);
}

} // namespace Model
} // namespace DTF

