#ifndef DTF_REQUEST_REQUEST_HPP
#define DTF_REQUEST_REQUEST_HPP

#include <QString>
#include <QMap>
#include <QVariant>
#include <QByteArray>

#include "Model/Model.hpp"

namespace DTF {
namespace Request {

class Request
{
public:
    explicit Request(quint32 requestId);
    explicit Request(QByteArray &data);
    Request(Model::Model model);
    Request(QList<Model::Model> models);
    virtual ~Request() {}

    QString &lastError();
    void setLastError(const QString &lastError);

    bool error() const;
    bool success() const;
    void setSuccess();
    quint32 id();

    /**
     * @brief Generate integer value for request string
     * @param String of requests derived class name
     * @param For recursion only ;)
     * @return Request id as integer
     *
     * Generates an request id. Thats required to detect
     * the type of Request objects in a switch statement
     * without compare a string.
     */
    constexpr static quint32 getRequestId(const char* request,
                                          quint32 value = 0)
    {
        return (*request == '\0') ?
                    value : getRequestId((request + 1), (*request + value));
    }

    Model::Model getModel() const;

    template<typename T>
    T getModel() const
    {
        T model;
        model.setData(m_model.data());

        return model;
    }

    void setModel(const Model::Model &model);

    QByteArray data();

    template<typename T>
    QList<T> getModels()
    {
        QList<T> models;
        Model::Model model;

        foreach(model, m_models) {
            T modelT;
            modelT.setData(model.data());
            models << modelT;
        }

        return models;
    }

    void setModels(QList<Model::Model> &models);

private:
    QString m_lastError;
    quint8 m_error = false;
    quint8 m_success = false;
    quint32 m_id;
    Model::Model m_model;
    QList<Model::Model> m_models;
};

} // namespace Request
} // namespace DTF

#endif // DTF_REQUEST_REQUEST_HPP
