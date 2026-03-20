#include "AccountAddRequest.hpp"

namespace DTF {
namespace Request {

AccountAddRequest::AccountAddRequest(Model::AccountModel &account)
    : Request(Request::getRequestType("AccountAddRequest"))
{
    setModel(account);
}

} // namespace Request
} // namespace DTF

