#ifndef DTF_MODEL_SESSIONMODEL_HPP
#define DTF_MODEL_SESSIONMODEL_HPP

#include <QMetaType>

#include "Model.hpp"
#include "AccountModel.hpp"

namespace DTF {
namespace Model {

class SessionModel : public Model
{
public:
    SessionModel();

    QString token();
    AccountModel account();
    QDateTime expire();
    bool isMaster();
    bool isSlave();
    QString transformUsername();

    void setToken(const QString &value);
    void setAccount(const AccountModel &value);
    void setExpire(const QDateTime &value);
    void setMaster();
    void setSlave();
    void setTransformUsername(QString username);


private:
    enum {
        TOKEN,
        ACCOUNT,
        EXPIRE,
        MASTER,
        TRANSFORMUSERNAME
    };
};

} // namespace Model
} // namespace DTF

Q_DECLARE_METATYPE(DTF::Model::SessionModel)

#endif // DTF_MODEL_SESSIONMODEL_HPP
