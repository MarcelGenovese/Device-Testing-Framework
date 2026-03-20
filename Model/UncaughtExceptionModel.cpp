#include "UncaughtExceptionModel.hpp"

namespace DTF {
namespace Model {

UncaughtExceptionModel::UncaughtExceptionModel()
{

}

QString UncaughtExceptionModel::text()
{
    return value(TEXT).toString();
}

QStringList UncaughtExceptionModel::backtrace()
{
    return value(BACKTRACE).toStringList();
}

quint32 UncaughtExceptionModel::line()
{
    return value(LINE).toUInt();
}

ProgramModel UncaughtExceptionModel::program()
{
    return unserializeFromKey<ProgramModel>(PROGRAM);
}

void UncaughtExceptionModel::setText(QString text)
{
    setValue(TEXT, text);
}

void UncaughtExceptionModel::setBacktrace(QStringList backtrace)
{
    setValue(BACKTRACE, backtrace);
}

void UncaughtExceptionModel::setLine(quint32 line)
{
    setValue(LINE, line);
}

void UncaughtExceptionModel::setProgram(ProgramModel &model)
{
    serializeToKey(PROGRAM, model);
}

} // namespace Model
} // namespace DTF
