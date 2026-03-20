#include "DebugLogRequest.hpp"

namespace DTF {
namespace Request {

DebugLogRequest::DebugLogRequest(Model::LogModel &log)
    : Request(Request::getRequestType("DebugLogRequest"))
{
    setModel(log);
}

} // namespace Request
} // namespace DTF

