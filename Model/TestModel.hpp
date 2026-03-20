#ifndef DTF_MODEL_TESTMODEL_HPP
#define DTF_MODEL_TESTMODEL_HPP

#include "Model.hpp"
#include "ReportModel.hpp"

namespace DTF {
namespace Model {

class TestModel : public Model
{
public:
    TestModel();

    void setId(quint32 id);
    void setReport(ReportModel report);
    void setTitle(QString title);
    void setDescription(QString description);
    void setUnit(QString unit);
    void setMin(double min);
    void setMax(double max);
    void setResult(QVariant result);
    void setSerial(QString serial);
    void setCreated(QDateTime time);
    void setFinished(QDateTime time);
    void setExpected(double expected);

    quint32 id();
    ReportModel report();
    QString title();
    QString description();
    QString unit();
    double min();
    double max();
    QVariant result();
    QDateTime created();
    QDateTime finished();
    QString serial();
    double expected();
    bool isNullResult();

private:
    enum {
        ID,
        REPORT,
        TITLE,
        DESCRIPTION,
        UNIT,
        MIN,
        MAX,
        RESULT,
        CREATED,
        FINISHED,
        SERIAL,
        EXPECTED
    };
};

} // namespace Model
} // namespace DTF

#endif // DTF_MODEL_TESTMODEL_HPP
