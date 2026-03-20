#ifndef DTF_REQUEST_PROGRAMLOADREQUEST_HPP
#define DTF_REQUEST_PROGRAMLOADREQUEST_HPP

#include "Request.hpp"
#include "Model/ProgramModel.hpp"

namespace DTF {
namespace Request {

class ProgramLoadRequest : public Request
{
public:
    ProgramLoadRequest(Model::ProgramModel& model);
};

} // namespace Request
} // namespace DTF

#endif // DTF_REQUEST_PROGRAMLOADREQUEST_HPP
