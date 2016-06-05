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
    void setMin(float min);
    void setMax(float max);
    void setResult(float result);
    void setSerial(QString serial);
    void setCreated(QDateTime time);
    void setFinished(QDateTime time);
    void setExpected(float expected);

    quint32 id();
    ReportModel report();
    QString title();
    QString description();
    QString unit();
    float min();
    float max();
    float result();
    QDateTime created();
    QDateTime finished();
    QString serial();
    float expected();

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
