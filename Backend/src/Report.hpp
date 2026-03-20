#ifndef DTF_REPORT_HPP
#define DTF_REPORT_HPP

#include <QObject>
#include <QList>
#include <QVariant>
#include <QScriptValue>
#include "Model/TestModel.hpp"

namespace DTF {

class Report : public QObject
{
    Q_OBJECT
public:
    explicit Report(QObject *parent = 0);

signals:

public slots:
    quint32 create(QString serial, QString title, QString description, QScriptValue params, QString tpl);
    bool finish(quint32 reportId);

    quint32 createTest(quint32 reportId, QString title, QString description, QString unit, float min, float max, float expected);
    bool finishTest(quint32 testId, float result);

    QString lastError();

private:
    QString m_lastError;
};

} // namespace DTF

#endif // DTF_REPORT_HPP
