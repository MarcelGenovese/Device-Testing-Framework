#include "LoginRequest.hpp"

#include "Model/AccountModel.hpp"

namespace DTF {
namespace Request {

LoginRequest::LoginRequest(QString username, QString password)
    : Request(Request::getRequestType("LoginRequest"))
{
    Model::AccountModel account;
    account.setUsername(username);
    account.setPassword(password);
}

} // namespace Request
} // namespace DTF

