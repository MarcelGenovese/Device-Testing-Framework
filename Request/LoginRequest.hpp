#ifndef DTF_REQUEST_LOGIN_HPP
#define DTF_REQUEST_LOGIN_HPP

#include <QString>

#include "Request.hpp"

namespace DTF {
namespace Request {

class LoginRequest
        : public Request
{
public:
    LoginRequest(QString username, QString password);
};

} // namespace Request
} // namespace DTF

#endif // DTF_REQUEST_LOGIN_HPP
