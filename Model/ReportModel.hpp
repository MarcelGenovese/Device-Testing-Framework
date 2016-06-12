#ifndef DTF_MODEL_REPORTMODEL_HPP
#define DTF_MODEL_REPORTMODEL_HPP

#include "Model.hpp"
#include "AccountModel.hpp"
#include <QDateTime>
#include <QString>

namespace DTF {
namespace Model {

class ReportModel : public Model
{
public:
    ReportModel();

    void setId(quint32 id);
    void setTitle(QString title);
    void setDescription(QString description);
    void setAccount(AccountModel account);
    void setSerial(QString serial);
    void lock();
    void setResult(quint8 result);
    void setCreated(QDateTime date);
    void setFinished(QDateTime date);
    void setTpl(QString tpl);

    quint32 id();
    QString title();
    QString description();
    AccountModel account();
    bool isLocked();
    QDateTime created();
    QDateTime finished();
    QString serial();
    quint8 result();
    QString tpl();


private:
    enum {
        ID,
        TITLE,
        DESCRIPTION,
        CREATED,
        FINISHED,
        ACCOUNT,
        LOCKED,
        SERIAL,
        RESULT,
        TEMPLATE
    };
};

} // namespace Model
} // namespace DTF

#endif // DTF_MODEL_REPORTMODEL_HPP
