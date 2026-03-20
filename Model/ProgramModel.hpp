#ifndef DTF_MODEL_PROGRAMMODEL_HPP
#define DTF_MODEL_PROGRAMMODEL_HPP

#include <QMetaType>
#include "AccountModel.hpp"
#include <QDateTime>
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
    void setVersion(quint16 version);
    quint16 version();
    void enableAutoload();
    void disableAutoload();
    quint8 autoload();
    void setAutoload(bool enable);

    QDateTime created();
    void setCreated(const QDateTime &value);

    QDateTime modified();
    void setModified(const QDateTime &value);


private:
    enum {
        ID,
        NAME,
        TEXT,
        ACCOUNT,
        MODULE,
        CODE,
        CREATED,
        MODIFIED,
        VERSION,
        AUTOLOAD
    };
};

} // namespace Model
} // namespace DTF

Q_DECLARE_METATYPE(DTF::Model::ProgramModel)

#endif // DTF_MODEL_PROGRAMMODEL_HPP
