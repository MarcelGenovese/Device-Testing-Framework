#ifndef DTF_REQUEST_LOGSREQUEST_HPP
#define DTF_REQUEST_LOGSREQUEST_HPP

#include "Request.hpp"
#include "Model/AccountModel.hpp"
#include "Model/FilterModel.hpp"
#include <QtGlobal>

namespace DTF {
namespace Request {

class LogsRequest : public Request
{
public:
    LogsRequest(Model::FilterModel &filter);
};

} // namespace Request
} // namespace DTF

#endif // DTF_REQUEST_LOGSREQUEST_HPP
