#ifndef DTF_REQUEST_SCRIPTEXCEPTIONREQUEST_HPP
#define DTF_REQUEST_SCRIPTEXCEPTIONREQUEST_HPP

#include "Request.hpp"
#include "Model/UncaughtExceptionModel.hpp"

namespace DTF {
namespace Request {

class ScriptExceptionRequest : public Request
{
public:
    ScriptExceptionRequest(Model::UncaughtExceptionModel &model);
};

} // namespace Request
} // namespace DTF

#endif // DTF_REQUEST_SCRIPTEXCEPTIONREQUEST_HPP
