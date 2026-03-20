#include "AccountDeleteRequest.hpp"

namespace DTF {
namespace Request {

AccountDeleteRequest::AccountDeleteRequest(Model::AccountModel &account)
    : Request(Request::getRequestType("AccountDeleteRequest"))
{
    setModel(account);
}

} // namespace Request
} // namespace DTF

