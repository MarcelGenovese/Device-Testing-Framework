#ifndef DTF_REQUEST_PROGRAMDELETEREQUEST_HPP
#define DTF_REQUEST_PROGRAMDELETEREQUEST_HPP

#include "Request.hpp"
#include "Model/ProgramModel.hpp"

namespace DTF {
namespace Request {

class ProgramDeleteRequest : public Request
{
public:
    ProgramDeleteRequest(Model::ProgramModel &program);
};

} // namespace Request
} // namespace DTF

#endif // DTF_REQUEST_PROGRAMDELETEREQUEST_HPP
