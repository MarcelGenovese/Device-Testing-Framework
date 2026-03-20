#include "SessionCreatedRequest.hpp"

namespace DTF {
namespace Request {

SessionCreatedRequest::SessionCreatedRequest(Model::SessionModel &session)
    : Request(Request::getRequestType("SessionCreatedRequest"))
{
    setModel(session);
}

} // namespace Request
} // namespace DTF

