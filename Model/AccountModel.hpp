#ifndef DTF_MODEL_ACCOUNT_HPP
#define DTF_MODEL_ACCOUNT_HPP

#include <QString>
#include <QDateTime>

#include "Model.hpp"

namespace DTF {
namespace Model {

class AccountModelModel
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

private:
    enum {
        ID,
        USERNAME,
        PASSWORD,
        FIRSTNAME,
        LASTNAME,
        INITIALS,
        CREATED,
        MODIFIED,
        LASTLOGIN,
        LOGINIP,
    };
};

} // namespace Model
} // namespace DTF

#endif // DTF_MODEL_ACCOUNT_HPP
