#include "TestModel.hpp"

namespace DTF {
namespace Model {

TestModel::TestModel()
{

}

void TestModel::setId(quint32 id)
{
    setValue(ID, id);
}

void TestModel::setReport(ReportModel report)
{
    serializeToKey(REPORT, report);
}

void TestModel::setTitle(QString title)
{
    setValue(TITLE, title);
}

void TestModel::setDescription(QString description)
{
    setValue(DESCRIPTION, description);
}

void TestModel::setUnit(QString unit)
{
    setValue(UNIT, unit);
}

void TestModel::setMin(float min)
{
    setValue(MIN, min);
}

void TestModel::setMax(float max)
{
    setValue(MAX, max);
}

void TestModel::setResult(float result)
{
    setValue(RESULT, result);
}

void TestModel::setSerial(QString serial)
{
    setValue(SERIAL, serial);
}

void TestModel::setCreated(QDateTime time)
{
    setValue(CREATED, time);
}

void TestModel::setFinished(QDateTime time)
{
    setValue(FINISHED, time);
}

void TestModel::setExpected(float expected)
{
    setValue(EXPECTED, expected);
}

quint32 TestModel::id()
{
    return value(ID).toUInt();
}

ReportModel TestModel::report()
{
    return unserializeFromKey<ReportModel>(REPORT);
}

QString TestModel::title()
{
    return value(TITLE).toString();
}

QString TestModel::description()
{
    return value(DESCRIPTION).toString();
}

QString TestModel::unit()
{
    return value(UNIT).toString();
}

float TestModel::min()
{
    return value(MIN).toFloat();
}

float TestModel::max()
{
    return value(MAX).toFloat();
}

float TestModel::result()
{
    return value(RESULT).toFloat();
}

QDateTime TestModel::created()
{
    return value(CREATED).toDateTime();
}

QDateTime TestModel::finished()
{
    return value(FINISHED).toDateTime();
}

QString TestModel::serial()
{
    return value(SERIAL).toString();
}

float TestModel::expected()
{
    return value(EXPECTED).toFloat();
}

} // namespace Model
} // namespace DTF
