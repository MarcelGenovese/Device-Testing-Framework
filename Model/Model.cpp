#include "Model.hpp"

namespace DTF {
namespace Model {

const quint8 Model::m_className = 255;
const quint8 Model::m_valid = 254;
const quint8 Model::m_empty = 253;
const quint8 Model::m_lastError = 252;

Model::Model(QString className)
{
    m_data[m_className] = className;
    m_data[m_empty] = true;
    setInvalid();
}



/**
 * @brief Returns the value corresponding to the given id.
 * @param ID of the requested data field.
 * @return Reference to a QVariant containing the data.
 *
 * This function returns the data to a given ID. It's required
 * to set and get data via this proxy function by all derived
 * make it possible to "serialize" Models without an overloaded
 * operator like << and >>.
 */
QVariant &Model::value(quint8 id)
{
    return m_data[id];
}



/**
 * @brief Checks if a model is empty or not.
 *
 * Tells us if the model is empty or not. Thats important to
 * know for i.e. error checking. When a empty model is returned
 * by an data driver this can mean that an error occured or even
 * anything went wrong.
 */
bool Model::isEmpty()
{
    return m_data[m_empty].toBool();
}


/**
 * @brief Check if a model is valid.
 *
 * Returns true or false if a model is valid or invalid.
 */
bool Model::isValid()
{
    return m_data[m_valid].toBool();
}



/**
 * @brief Make a model valid
 *
 * Specifies if the model contains a valid data record.
 * I.e. its relevant to know if a valid record is returned if
 * we want to know if the returned data is consistend.
 */
void Model::setValid()
{
   m_data[m_valid] = true;
}



/**
 * @brief Make a model invalid
 *
 * Specifies if the model contains an invalid data record.
 * I.e. its relevant to know if an invalid record is returned if
 * we want to know if an error occured.
 */
void Model::setInvalid()
{
    m_data[m_valid] = false;
}

QString Model::className()
{
    return m_data[m_className].toString();
}

QMap<quint8, QVariant> Model::data() const
{
    return m_data;
}

void Model::setData(const QMap<quint8, QVariant> &data)
{
    m_data = data;
}

void Model::setLastError(QString lastError)
{
    setValue(m_lastError, lastError);
}

QString Model::lastError()
{
    return value(m_lastError).toString();
}

QDataStream &operator<<(QDataStream &out, const Model &model)
{
    out << model.data();
    return out;
}

QDataStream &operator>>(QDataStream &in, Model &model)
{
    QMap<quint8, QVariant> data;
    in >> data;
    model.setData(data);
    return in;
}



} // namespace Model
} // namespace DTF

