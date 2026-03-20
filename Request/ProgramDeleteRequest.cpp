#include "ProgramDeleteRequest.hpp"

namespace DTF {
namespace Request {

ProgramDeleteRequest::ProgramDeleteRequest(Model::ProgramModel &program)
    : Request(Request::getRequestType("ProgramDeleteRequest"))
{
    setModel(program);
}

} // namespace Request
} // namespace DTF

