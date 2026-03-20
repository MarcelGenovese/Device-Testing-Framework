#include "LogsRequest.hpp"

namespace DTF {
namespace Request {

LogsRequest::LogsRequest(Model::FilterModel &filter)
    : Request(Request::getRequestType("LogsRequest"))
{
    setModel(filter);
}

} // namespace Request
} // namespace DTF

