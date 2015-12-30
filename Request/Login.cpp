#include "Login.hpp"

#include "Model/Account.hpp"

namespace DTF {
namespace Request {

Login::Login(QString username, QString password)
    : Request(Request::getRequestId("Login"))
{
    Model::Account account;
    account.setUsername(username);
    account.setPassword(password);
}

} // namespace Request
} // namespace DTF

