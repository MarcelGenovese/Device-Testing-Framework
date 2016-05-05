#ifndef DTF_REQUEST_PROGRAMUNLOADREQUEST_HPP
#define DTF_REQUEST_PROGRAMUNLOADREQUEST_HPP

#include "Request.hpp"
#include "Model/ProgramModel.hpp"

namespace DTF {
namespace Request {

class ProgramUnloadRequest : public Request
{
public:
    ProgramUnloadRequest(Model::ProgramModel& model);
};

} // namespace Request
} // namespace DTF

#endif // DTF_REQUEST_PROGRAMUNLOADREQUEST_HPP
