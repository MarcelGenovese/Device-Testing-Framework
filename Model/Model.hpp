#ifndef DTF_MODEL_MODEL_HPP
#define DTF_MODEL_MODEL_HPP

#include <QString>
#include <QMap>
#include <QList>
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

    /**
     * @brief Add a value to the data field with the given ID.
     * @param id
     * @param data
     */
    template<typename T>
    void setValue(quint8 id, const T &data)
    {
        QVariant value;
        value.setValue(data);
        m_data[m_empty] = false;
        m_data[id] = value;
    }

    template <typename T>
    void serializeToKey(quint8 id, T value)
    {
        QByteArray bytes;
        QDataStream out(&bytes, QIODevice::WriteOnly);
        out << value;

        setValue(id, bytes);
    }

    template <typename T>
    T unserializeFromKey(quint8 key)
    {
        T data;
        QByteArray bytes = value(key).toByteArray();
        QDataStream in(&bytes, QIODevice::ReadOnly);
        in >> data;

        return data;
    }

    QVariant &value(quint8 id);
    bool isEmpty();
    bool isValid();
    void setValid();
    void setInvalid();

    QString className();

    QMap<quint8, QVariant> data() const;
    void setData(const QMap<quint8, QVariant> &data);
    void setClassName(const QString &className);

    void setLastError(QString lastError);
    QString lastError();

private:
    QMap<quint8, QVariant> m_data;

    static const quint8 m_className;
    static const quint8 m_valid;
    static const quint8 m_empty;
    static const quint8 m_lastError;
};

QDataStream &operator<<(QDataStream &out, const Model &Model);
QDataStream &operator>>(QDataStream &in, Model &model);

} // namespace Model
} // namespace DTF

#endif // DTF_MODEL_MODEL_HPP
