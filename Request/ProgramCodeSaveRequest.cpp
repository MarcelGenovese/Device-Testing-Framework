#include "ProgramCodeSaveRequest.hpp"

namespace DTF {
namespace Request {

ProgramCodeSaveRequest::ProgramCodeSaveRequest(Model::ProgramModel model)
    : Request(Request::getRequestType("ProgramCodeSaveRequest"))
{
    setModel(model);
}

} // namespace Request
} // namespace DTF
