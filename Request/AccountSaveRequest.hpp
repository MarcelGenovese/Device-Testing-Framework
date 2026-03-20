#ifndef DTF_REQUEST_ACCOUNTSAVEREQUEST_HPP
#define DTF_REQUEST_ACCOUNTSAVEREQUEST_HPP

#include "Request/Request.hpp"
#include "Model/AccountModel.hpp"

namespace DTF {
namespace Request {

class AccountSaveRequest : public Request
{
public:
    AccountSaveRequest(Model::AccountModel &account);
};

} // namespace Request
} // namespace DTF

#endif // DTF_REQUEST_ACCOUNTSAVEREQUEST_HPP
