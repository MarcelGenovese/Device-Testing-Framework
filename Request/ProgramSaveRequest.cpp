#include "ProgramSaveRequest.hpp"

namespace DTF {
namespace Request {

ProgramSaveRequest::ProgramSaveRequest(Model::ProgramModel &program)
    : Request(Request::getRequestType("ProgramSaveRequest"))
{
    setModel(program);
}

} // namespace Request
} // namespace DTF

