#ifndef DTF_REQUEST_PROGRAMCODESAVEREQUEST_HPP
#define DTF_REQUEST_PROGRAMCODESAVEREQUEST_HPP

#include "Request.hpp"
#include "Model/ProgramModel.hpp"

namespace DTF {
namespace Request {

class ProgramCodeSaveRequest : public Request
{
public:
    ProgramCodeSaveRequest(Model::ProgramModel model);
};

} // namespace Request
} // namespace DTF

#endif // DTF_REQUEST_PROGRAMCODESAVEREQUEST_HPP
