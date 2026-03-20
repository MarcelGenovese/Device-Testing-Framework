#include "ScriptExceptionRequest.hpp"

namespace DTF {
namespace Request {

ScriptExceptionRequest::ScriptExceptionRequest(Model::UncaughtExceptionModel &model)
    : Request(Request::getRequestType("ScriptExceptionRequest"))
{
    setModel(model);
}

} // namespace Request
} // namespace DTF
