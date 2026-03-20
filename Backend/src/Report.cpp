#include "Report.hpp"
#include "Core.hpp"
#include <QScriptValueIterator>

namespace DTF {

Report::Report(QObject *parent) : QObject(parent)
{

}

quint32 Report::create(QString serial, QString title, QString description, QScriptValue params, QString tpl)
{
    if(serial.isEmpty() || title.isEmpty()) return 0;

    Model::SessionModel session = CORE->data().findValidMasterSession();
    Model::AccountModel account;

    if(!session.token().isEmpty())
        account = session.account();

    QMap<QString, QString> mapParams;
    QScriptValueIterator itr(params);
    while(itr.hasNext())
    {
        itr.next();
        mapParams[itr.name()] = qscriptvalue_cast<QMap<QString, QString>::mapped_type>(itr.value());
    }

    Model::ReportModel report;
    report.setSerial(serial);
    report.setTitle(title);
    report.setDescription(description);
    report.setAccount(account);
    report.setTpl(tpl);
    report.setParams(mapParams);

    report = CORE->data().createReport(report);

    if(report.id()) {
        return report.id();
    }

    m_lastError = CORE->data().lastError();
    return 0;
}

bool Report::finish(quint32 reportId)
{
    if(!reportId) return false;

    Model::ReportModel report;
    report.setId(reportId);

    bool result = CORE->data().finishReport(report);

    if(result) {
        return true;
    }

    m_lastError = CORE->data().lastError();
    return false;
}

quint32 Report::createTest(quint32 reportId, QString title, QString description, QString unit, float min, float max, float expected)
{
    if(!reportId || title.isEmpty()) return 0;

    Model::TestModel test;
    test.setReport(CORE->data().findReportById(reportId));
    test.setTitle(title);
    test.setDescription(description);
    test.setUnit(unit);
    test.setMin(min);
    test.setMax(max);
    test.setExpected(expected);

    test = CORE->data().createTest(test);

    if(test.id()) {
        return test.id();
    }

    m_lastError = CORE->data().lastError();
    return 0;
}

bool Report::finishTest(quint32 testId, float result)
{
    if(!testId) return false;

    Model::TestModel test;
    test.setId(testId);
    test.setResult(result);

    bool retVal = CORE->data().finishTest(test);

    if(retVal) {
        return true;
    }

    m_lastError = CORE->data().lastError();
    return false;
}

QString Report::lastError()
{
    QString error = m_lastError;
    m_lastError.clear();
    return error;
}

} // namespace DTF
