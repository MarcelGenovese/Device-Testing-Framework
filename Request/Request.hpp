#ifndef DTF_REQUEST_REQUEST_HPP
#define DTF_REQUEST_REQUEST_HPP

#include <QString>
#include <QMap>
#include <QVariant>
#include <QByteArray>
#include <QDateTime>

#include "Model/Model.hpp"

#define REQUEST_DEFAULT_TIMEOUT 10

namespace DTF {
namespace Request {

class Request
{
public:
    explicit Request(quint32 requestType);
    explicit Request(QByteArray &data);
    Request(Model::Model model);
    Request(QList<Model::Model> models);
    virtual ~Request() {
        m_blockedIds.remove(id());
    }

    QString &lastError();
    void setLastError(const QString &lastError);

    bool error() const;
    bool success() const;
    void setSuccess();
    quint32 type();
    bool timedout();
    quint32 lifetime();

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
    constexpr static quint32 getRequestType(const char* request,
                                          quint32 value = 0)
    {
        return (*request == '\0') ?
                    value : getRequestType((request + 1), (*request + value));
    }

    Model ::Model getModel() const;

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

    template<typename T>
    void setModels(QList<T> models)
    {
        foreach(T model, models) {
            m_models << model;
        }
    }

    quint32 id() const;
    void setId(const quint32 &id);

    QString sessionToken();
    void setSessionToken(QString token);

    void setTimeout(const quint32 &timeout);

private:
    QString m_lastError;
    quint8 m_error = false;
    quint8 m_success = false;
    quint32 m_type;
    quint32 m_id = 0;
    QString m_sessionToken;
    Model::Model m_model;
    QList<Model::Model> m_models;
    quint32 m_created;
    QDateTime m_dateTime;
    static QMap<quint32, bool> m_blockedIds;
    static quint32 getFreeId();
    quint32 m_timeout = REQUEST_DEFAULT_TIMEOUT;
};

} // namespace Request
} // namespace DTF

#endif // DTF_REQUEST_REQUEST_HPP
