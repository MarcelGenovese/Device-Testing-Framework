#ifndef DTF_REQUEST_SESSIONTRANSFORMEDREQUEST_HPP
#define DTF_REQUEST_SESSIONTRANSFORMEDREQUEST_HPP

#include "Request.hpp"
#include "Model/SessionModel.hpp"

namespace DTF {
namespace Request {

class SessionTransformedRequest : public Request
{
public:
    SessionTransformedRequest(Model::SessionModel &session);
};

} // namespace Request
} // namespace DTF

#endif // DTF_REQUEST_SESSIONTRANSFORMEDREQUEST_HPP
