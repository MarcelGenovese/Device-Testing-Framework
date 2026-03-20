#ifndef DTF_MODEL_FILTERMODEL_HPP
#define DTF_MODEL_FILTERMODEL_HPP


#include "Model.hpp"
#include "AccountModel.hpp"
#include <QtGlobal>
#include <QString>
#include <QDateTime>

namespace DTF {
namespace Model {

class FilterModel : public Model
{
public:
    FilterModel();

    quint32 id();
    qint16  priority();
    qint16  limit();
    AccountModel account();
    QString text();
    QDateTime created();

    void setId(quint32 id = 0);
    void setPriority(qint16  priority = -1);
    void setLimit(qint16  limit = -1);
    void setAccount(AccountModel &account);
    void setText(QString text = "");
    void setCreated(QDateTime created);

private:
    enum {
        ID,
        PRIORITY,
        DATETIME,
        ACCOUNT,
        TEXT,
        LIMIT
    };
};

} // namespace Model
} // namespace DTF

#endif // DTF_MODEL_FILTERMODEL_HPP
