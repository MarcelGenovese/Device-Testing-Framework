#ifndef DTF_MODEL_MODEL_HPP
#define DTF_MODEL_MODEL_HPP

#include <QString>
#include <QMap>
#include <QVariant>
#include <QDataStream>


namespace DTF {
namespace Model {



class Model
{
public:
    Model() {}
    Model(QString className);
    virtual ~Model() {}

    void setValue(quint8 id, const QVariant data);
    QVariant &value(quint8 id);
    bool isEmpty();
    bool isValid();
    void setValid();
    void setInvalid();

    QString className();

    QMap<quint8, QVariant> data() const;
    void setData(const QMap<quint8, QVariant> &data);
    void setClassName(const QString &className);

private:
    QMap<quint8, QVariant> m_data;

    quint8 m_className = 255;
    quint8 m_valid = 254;
    quint8 m_empty = 253;
};

QDataStream &operator<<(QDataStream &out, const Model &Model);
QDataStream &operator>>(QDataStream &in, Model &model);

} // namespace Model
} // namespace DTF

#endif // DTF_MODEL_MODEL_HPP
