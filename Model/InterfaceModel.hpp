#ifndef DTF_MODEL_INTERFACEMODEL_HPP
#define DTF_MODEL_INTERFACEMODEL_HPP

#include "Model.hpp"

#include <QDateTime>
#include <QString>
#include "Model/AccountModel.hpp"

namespace DTF {
namespace Model {

class InterfaceModel : public Model
{
public:
    InterfaceModel();

    void setId(quint32 id);
    void setTitle(QString title);
    void setVersion(QString version);
    void setCode(QString code);
    void setAccount(AccountModel account);
    void setCreated(QDateTime date);
    void setModified(QDateTime date);

    quint32 id();
    QString title();
    QString version();
    QString code();
    AccountModel account();
    QDateTime created();
    QDateTime modified();

private:
    enum {
        ID,
        TITLE,
        VERSION,
        CODE,
        ACCOUNT,
        CREATED,
        MODIFIED
    };
};

} // namespace Model
} // namespace DTF

Q_DECLARE_METATYPE(DTF::Model::InterfaceModel)

#endif // DTF_MODEL_INTERFACEMODEL_HPP
