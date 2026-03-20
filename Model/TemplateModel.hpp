#ifndef DTF_MODEL_TEMPLATEMODEL_HPP
#define DTF_MODEL_TEMPLATEMODEL_HPP

#include "Model.hpp"
#include "AccountModel.hpp"
#include <QString>
#include <QDateTime>

namespace DTF {
namespace Model {

class TemplateModel : public Model
{
public:
    TemplateModel();

    quint32 id();
    QString name();
    QString code();
    QString version();
    AccountModel account();
    QDateTime created();
    QDateTime modified();

    void setId(quint32 id);
    void setName(QString name);
    void setCode(QString code);
    void setVersion(QString version);
    void setAccount(AccountModel model);
    void setCreated(QDateTime time);
    void setModified(QDateTime time);

private:
    enum {
        ID,
        NAME,
        CODE,
        VERSION,
        ACCOUNT,
        CREATED,
        MODIFIED
    };
};

} // namespace Model
} // namespace DTF

Q_DECLARE_METATYPE(DTF::Model::TemplateModel)

#endif // DTF_MODEL_TEMPLATEMODEL_HPP
