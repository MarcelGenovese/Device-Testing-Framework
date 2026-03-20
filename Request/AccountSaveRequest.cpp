#include "AccountSaveRequest.hpp"

namespace DTF {
namespace Request {

AccountSaveRequest::AccountSaveRequest(Model::AccountModel &account)
    : Request(Request::getRequestType("AccountSaveRequest"))
{
    setModel(account);
}

} // namespace Request
} // namespace DTF

