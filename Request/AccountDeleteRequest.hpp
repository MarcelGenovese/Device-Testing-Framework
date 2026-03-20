#ifndef DTF_REQUEST_ACCOUNTDELETEREQUEST_HPP
#define DTF_REQUEST_ACCOUNTDELETEREQUEST_HPP

#include "Request/Request.hpp"
#include "Model/AccountModel.hpp"

namespace DTF {
namespace Request {

class AccountDeleteRequest : public Request
{
public:
    AccountDeleteRequest(Model::AccountModel &account);
};

} // namespace Request
} // namespace DTF

#endif // DTF_REQUEST_ACCOUNTDELETEREQUEST_HPP
