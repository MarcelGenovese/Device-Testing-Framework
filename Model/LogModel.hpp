#ifndef DTF_MODEL_LOGMODEL_HPP
#define DTF_MODEL_LOGMODEL_HPP

#include <QDateTime>
#include <QMetaType>
#include "AccountModel.hpp"

#include "Model.hpp"

namespace DTF {
namespace Model {

class LogModel : public Model
{
public:
    LogModel();

    quint32 id();
    quint8  priority();
    QDateTime created();
    QString text();
    AccountModel account();

    void setId(quint32 value);
    void setPriority(quint8 value);
    void setCreated(const QDateTime &value);
    void setText(const QString &value);
    void setAccount(const AccountModel &value);

private:
    enum {
        ID,
        PRIORITY,
        CREATED,
        TEXT,
        ACCOUNT
    };
};

} // namespace Model
} // namespace DTF

Q_DECLARE_METATYPE(DTF::Model::LogModel)

#endif // DTF_MODEL_LOGMODEL_HPP
