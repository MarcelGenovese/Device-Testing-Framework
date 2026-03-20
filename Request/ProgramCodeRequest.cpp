#include "ProgramCodeRequest.hpp"

namespace DTF {
namespace Request {

ProgramCodeRequest::ProgramCodeRequest(Model::ProgramModel model)
    : Request(Request::getRequestType("ProgramCodeRequest"))
{
    setModel(model);
}

} // namespace Request
} // namespace DTF
