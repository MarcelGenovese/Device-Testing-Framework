#include "ProgramModel.hpp"

namespace DTF {
namespace Model {

ProgramModel::ProgramModel()
    : Model("ProgramModel")
{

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
    return value(ACCOUNT).value<AccountModel>();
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
    setValue(ACCOUNT, value);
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

} // namespace Model
} // namespace DTF

