#ifndef DTF_MODEL_HOSTMODEL_HPP
#define DTF_MODEL_HOSTMODEL_HPP

#include "Model/Model.hpp"

#include <QString>
#include <QMetaType>

namespace DTF {
namespace Model {

class HostModel
        : public Model
{
public:
    HostModel();

    QString name();
    void setName(const QString &value);

    QString host();
    void setHost(const QString &value);

    quint16 port();
    void setPort(const quint16 &value);

private:
    enum {
        NAME,
        HOST,
        PORT
    };
};

} // namespace Model
} // namespace DTF

Q_DECLARE_METATYPE(DTF::Model::HostModel)

#endif // DTF_MODEL_HOSTMODEL_HPP
