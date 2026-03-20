#ifndef DTFD_REQUEST_REPORTSREQUEST_HPP
#define DTFD_REQUEST_REPORTSREQUEST_HPP

#include "Request.hpp"
#include "Model/FilterModel.hpp"

namespace DTF {
namespace Request {

class ReportsRequest : public Request
{
public:
    ReportsRequest(Model::FilterModel &filter);
};

} // namespace Request
} // namespace DTFD

#endif // DTFD_REQUEST_REPORTSREQUEST_HPP
