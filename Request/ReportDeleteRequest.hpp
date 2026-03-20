#ifndef DTF_REQUEST_REPORTDELETEREQUEST_HPP
#define DTF_REQUEST_REPORTDELETEREQUEST_HPP

#include "Request.hpp"
#include "Model/ReportModel.hpp"

namespace DTF {
namespace Request {

class ReportDeleteRequest : public Request
{
public:
    ReportDeleteRequest(Model::ReportModel &report);
};

} // namespace Request
} // namespace DTF

#endif // DTF_REQUEST_REPORTDELETEREQUEST_HPP
