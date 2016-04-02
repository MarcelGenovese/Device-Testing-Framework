#include "LogsRequest.hpp"

namespace DTF {
namespace Request {

LogsRequest::LogsRequest(Model::LogModel &log)
    : Request(Request::getRequestType("LogsRequest"))
{
    setModel(log);
}

} // namespace Request
} // namespace DTF

