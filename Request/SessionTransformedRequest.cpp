#include "SessionTransformedRequest.hpp"

namespace DTF {
namespace Request {

SessionTransformedRequest::SessionTransformedRequest(Model::SessionModel &session)
    : Request(Request::getRequestType("SessionTransformedRequest"))
{
    setModel(session);
}

} // namespace Request
} // namespace DTF

