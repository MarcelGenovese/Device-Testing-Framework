#ifndef DTF_REQUEST_PROGRAMSAVEREQUEST_HPP
#define DTF_REQUEST_PROGRAMSAVEREQUEST_HPP

#include "Request.hpp"
#include "Model/ProgramModel.hpp"

namespace DTF {
namespace Request {

class ProgramSaveRequest : public Request
{
public:
    ProgramSaveRequest(Model::ProgramModel &program);
};

} // namespace Request
} // namespace DTF

#endif // DTF_REQUEST_PROGRAMSAVEREQUEST_HPP
