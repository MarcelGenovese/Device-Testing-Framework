#include "ProgramUnloadRequest.hpp"

namespace DTF {
namespace Request {

ProgramUnloadRequest::ProgramUnloadRequest(Model::ProgramModel &model)
    : Request(Request::getRequestType("ProgramUnloadRequest"))
{
    setModel(model);
}

} // namespace Request
} // namespace DTF

