#ifndef DTF_MODEL_INTERFACESIGNALMODEL_HPP
#define DTF_MODEL_INTERFACESIGNALMODEL_HPP

#include "Model.hpp"
#include <QString>
#include <QVariant>
#include <QDateTime>

namespace DTF {
namespace Model {

class InterfaceSignalModel : public Model
{
public:
    InterfaceSignalModel();

    void setType(QString type);
    void setObject(QString object);
    void setParam(QVariant param);
    void setProperty(QString property);
    void setTime(QDateTime time);

    QString type();
    QString object();
    QVariant param();
    QString property();
    QDateTime time();

private:
    enum {
        TYPE,
        OBJECT,
        PARAM,
        PROPERTY,
        DATETIME
    };
};

} // namespace Model
} // namespace DTF

Q_DECLARE_METATYPE(DTF::Model::InterfaceSignalModel)

#endif // DTF_MODEL_INTERFACESIGNALMODEL_HPP
