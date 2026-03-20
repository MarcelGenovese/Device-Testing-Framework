#ifndef DTF_REQUEST_DEBUGLOGREQUEST_HPP
#define DTF_REQUEST_DEBUGLOGREQUEST_HPP

#include "Request.hpp"
#include "Model/LogModel.hpp"

namespace DTF {
namespace Request {

class DebugLogRequest : public Request
{
public:
    DebugLogRequest(Model::LogModel &log);
};

} // namespace Request
} // namespace DTF

#endif // DTF_REQUEST_DEBUGLOGREQUEST_HPP
