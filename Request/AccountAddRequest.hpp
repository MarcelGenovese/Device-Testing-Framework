#ifndef DTF_REQUEST_ACCOUNTADDREQUEST_HPP
#define DTF_REQUEST_ACCOUNTADDREQUEST_HPP

#include "Request/Request.hpp"
#include "Model/AccountModel.hpp"

namespace DTF {
namespace Request {

class AccountAddRequest : public Request
{
public:
    AccountAddRequest(Model::AccountModel &account);
};

} // namespace Request
} // namespace DTF

#endif // DTF_REQUEST_ACCOUNTADDREQUEST_HPP
