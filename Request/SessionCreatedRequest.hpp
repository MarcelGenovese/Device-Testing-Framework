#ifndef DTF_REQUEST_SESSIONCREATEDREQUEST_HPP
#define DTF_REQUEST_SESSIONCREATEDREQUEST_HPP

#include "Request.hpp"
#include "Model/SessionModel.hpp"

namespace DTF {
namespace Request {

class SessionCreatedRequest : public Request
{
public:
    SessionCreatedRequest(Model::SessionModel &session);
};

} // namespace Request
} // namespace DTF

#endif // DTF_REQUEST_SESSIONCREATEDREQUEST_HPP
