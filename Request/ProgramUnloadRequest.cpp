#include "ProgramUnloadRequest.hpp"

namespace DTF {
namespace Request {

ProgramUnloadRequest::ProgramUnloadRequest()
    : Request(Request::getRequestType("ProgramUnloadRequest"))
{
}

} // namespace Request
} // namespace DTF

