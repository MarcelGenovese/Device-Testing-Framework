#ifndef DTF_MODEL_ACCOUNTMODEL_HPP
#define DTF_MODEL_ACCOUNTMODEL_HPP

#include <QString>
#include <QDateTime>
#include <QMetaType>

#include "Model.hpp"
#include "RoleModel.hpp"

namespace DTF {
namespace Model {

class AccountModel
        : public Model
{
public:
    AccountModel();

    quint32 id();
    void setId(const quint32 &value);

    QString username();
    void setUsername(const QString &value);

    QString password();
    void setPassword(const QString &value);
    void setPasswordByCleartext(const QString &value);
    bool hashMatchPassword(const QString &hash);
    void setPasswordByHash(QString hash);

    QString salt();
    void setSalt(const QString &value);

    QString firstName();
    void setFirstName(const QString &value);

    QString lastName();
    void setLastName(const QString &value);

    QString initials();
    void setInitials(const QString &value);

    QDateTime created();
    void setCreated(const QDateTime &value);

    QDateTime modified();
    void setModified(const QDateTime &value);

    QDateTime lastLogin();
    void setLastLogin(const QDateTime &value);

    QString loginIp();
    void setLoginIp(const QString &value);

    RoleModel role();
    void setRole(const RoleModel &role);

private:
    enum {
        ID,
        USERNAME,
        PASSWORD,
        SALT,
        FIRSTNAME,
        LASTNAME,
        INITIALS,
        CREATED,
        MODIFIED,
        LASTLOGIN,
        LOGINIP,
        ROLE
    };
};

} // namespace Model
} // namespace DTF

Q_DECLARE_METATYPE(DTF::Model::AccountModel)

#endif // DTF_MODEL_ACCOUNTMODEL_HPP
