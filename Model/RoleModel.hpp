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
    quint8 child();

    void setId(quint8 value);
    void setName(const QString &value);
    void setText(const QString &value);
    void setChild(quint8 value);

    constexpr static quint8 AdminRole = 1;
    constexpr static quint8 UserRole  = 2;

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
