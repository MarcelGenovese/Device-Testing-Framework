#ifndef DTF_MODEL_PROGRAMMODEL_HPP
#define DTF_MODEL_PROGRAMMODEL_HPP

#include <QMetaType>
#include "AccountModel.hpp"

#include "Model.hpp"

namespace DTF {
namespace Model {

class ProgramModel : public Model
{
public:
    ProgramModel();

    quint32 id();
    QString name();
    QString text();
    AccountModel account();
    bool isModule();
    QString code();

    void setId(quint32 value);
    void setName(const QString &value);
    void setText(const QString &value);
    void setAccount(const AccountModel &value);
    void setCode(const QString &value);
    void setModule();
    void setProgram();


private:
    enum {
        ID,
        NAME,
        TEXT,
        ACCOUNT,
        MODULE,
        CODE
    };
};

} // namespace Model
} // namespace DTF

Q_DECLARE_METATYPE(DTF::Model::ProgramModel)

#endif // DTF_MODEL_PROGRAMMODEL_HPP
