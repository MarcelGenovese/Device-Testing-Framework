#include "Request.hpp"
#include "QDataStream"

namespace DTF {
namespace Request {


QMap<quint32, bool> Request::m_blockedIds;


Request::Request(quint32 requestType)
    : m_type(requestType),
      #ifdef FRONTEND
      m_id(getFreeId()),
      #endif
      m_model(""),
      m_created(m_dateTime.currentDateTime().toTime_t())
{

}

quint32 Request::getFreeId()
{
    quint32 id = 1;

    while(m_blockedIds[id]) {
        id++;

        // Skip zero id. its reserved for master / server requests to clients
        if(id == 0) id++;
    }

    m_blockedIds[id] = true;

    return id;
}

void Request::setTimeout(const quint32 &timeout)
{
    m_timeout = timeout;
}

Request::Request(QByteArray &data)
    : m_model("")
{
    QMap<quint8, QVariant> modelData;
    QDataStream in(&data, QIODevice::ReadOnly);
    in.setVersion(QDataStream::Qt_5_5);

    in >> m_id >>
          m_type >>
          m_created >>
          m_lastError >>
          m_error >>
          m_success >>
          m_sessionToken >>
          modelData;

    m_model.setData(modelData);

    while(!in.atEnd()) {
        Model::Model model;
        in >> modelData;

        model.setData(modelData);

        m_models << model;
    }
}

Request::Request(Model::Model model)
    : m_model(model)
{

}

Request::Request(QList<Model::Model> models)
    : m_models(models)
{
}



/**
 * @brief Returns the last error.
 * @return String which describes the error
 *
 * This function returns the error string occured
 * while processing the request. If no error occured
 * this string will be empty.
 */
QString &Request::lastError()
{
    return m_lastError;
}



/**
 * @brief Set the error string to this request.
 * @param String describing the error
 *
 * Here we can set an error string describing the error occured while
 * processing this request obejct. This function also sets the m_error
 * flag to indicate via error() function if an error occured.
 */
void Request::setLastError(const QString &lastError)
{
    m_error = true;
    m_lastError = lastError;
}



/**
 * @brief Indicated if an error occured.
 * @return True on error, false if no error
 *
 * Indicates if an error occured while processing this request object.
 */
bool Request::error() const
{
    return m_error;
}



/**
 * @brief This function tells us if the request has success
 * @return True on success, false on error
 *
 * This function returns true if the request has success. This
 * happens if the backend or the frontend calls the setSuccess()
 * function.
 */
bool Request::success() const
{
    return m_success;
}



/**
 * @brief Makes the request success.
 *
 * This function sets the m_success flag to set this
 * request object into success mode. This occures if
 * an request was successfully processed by back- or frontend.
 */
void Request::setSuccess()
{
    m_success = true;
}


/**
 * @brief Request::modelId
 * @return
 */
quint32 Request::type()
{
    return m_type;
}



Model::Model Request::getModel() const
{
    return m_model;
}



void Request::setModel(const Model::Model &model)
{
    m_model = model;
}



QByteArray Request::data()
{
    QByteArray data;
    QDataStream out(&data, QIODevice::WriteOnly);
    out.setVersion(QDataStream::Qt_5_5);

    out << m_id <<
           m_type <<
           m_created <<
           m_lastError <<
           m_error <<
           m_success <<
           m_sessionToken <<
           m_model.data();

    Model::Model model;
    foreach(model, m_models) {
        out << model.data();
    }

    return data;
}


quint32 Request::id() const
{
    return m_id;
}

void Request::setId(const quint32 &id)
{
    m_id = id;
}

QString Request::sessionToken()
{
    return m_sessionToken;
}

void Request::setSessionToken(QString token)
{
    m_sessionToken = token;
}

quint32 Request::lifetime()
{
    return m_dateTime.currentDateTime().toTime_t () - m_created;
}

bool Request::timedout()
{
    return lifetime() >= m_timeout;
}


} // namespace Request
} // namespace DTF

