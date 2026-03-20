#include "ProgramAddRequest.hpp"

namespace DTF {
namespace Request {

ProgramAddRequest::ProgramAddRequest(Model::ProgramModel &program)
    : Request(Request::getRequestType("ProgramAddRequest"))
{
    setModel(program);
}

} // namespace Request
} // namespace DTF

