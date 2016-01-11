#ifndef DTF_MODEL_ROLEMODEL_HPP
#define DTF_MODEL_ROLEMODEL_HPP

#include <QMetaType>
#include <QList>

#include "Model.hpp"

namespace DTF {
namespace Model {


class RoleModel : public Model
{
public:
    RoleModel();

    quint8 id();
    QString name();
    QString text();
    QList<RoleModel> child();

    void setId(quint8 value);
    void setName(const QString &value);
    void setText(const QString &value);
    void setChild(QList<RoleModel> &value);

private:
    enum {
        ID,
        NAME,
        TEXT,
        CHILD
    };
};

} // namespace Model
} // namespace DTF

Q_DECLARE_METATYPE(DTF::Model::RoleModel)

#endif // DTF_MODEL_ROLEMODEL_HPP
