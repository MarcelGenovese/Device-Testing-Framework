#ifndef DTF_REQUEST_LOGSREQUEST_HPP
#define DTF_REQUEST_LOGSREQUEST_HPP

#include "Request.hpp"
#include "Model/AccountModel.hpp"
#include "Model/LogModel.hpp"
#include <QtGlobal>

namespace DTF {
namespace Request {

class LogsRequest : public Request
{
public:
    LogsRequest(Model::LogModel &log);
};

} // namespace Request
} // namespace DTF

#endif // DTF_REQUEST_LOGSREQUEST_HPP
