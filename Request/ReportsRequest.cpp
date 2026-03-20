#include "ReportsRequest.hpp"

namespace DTF {
namespace Request {

ReportsRequest::ReportsRequest(Model::FilterModel &filter)
    : Request(Request::getRequestType("ReportsRequest"))
{
    setModel(filter);
}

} // namespace Request
} // namespace DTFD
