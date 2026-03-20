#include "ProgramLoadRequest.hpp"

namespace DTF {
namespace Request {

ProgramLoadRequest::ProgramLoadRequest(Model::ProgramModel& model)
    : Request(Request::getRequestType("ProgramLoadRequest"))
{
    setModel(model);
}

} // namespace Request
} // namespace DTF

