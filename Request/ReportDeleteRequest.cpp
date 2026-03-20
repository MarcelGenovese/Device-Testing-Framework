#include "ReportDeleteRequest.hpp"

namespace DTF {
namespace Request {

ReportDeleteRequest::ReportDeleteRequest(Model::ReportModel &report)
    : Request(Request::getRequestType("ReportDeleteRequest"))
{
    setModel(report);
}

} // namespace Request
} // namespace DTF
