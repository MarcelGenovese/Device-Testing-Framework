#ifndef DTF_REQUEST_PROGRAMADDREQUEST_HPP
#define DTF_REQUEST_PROGRAMADDREQUEST_HPP

#include "Request.hpp"
#include "Model/ProgramModel.hpp"

namespace DTF {
namespace Request {

class ProgramAddRequest : public Request
{
public:
    ProgramAddRequest(Model::ProgramModel &program);
};

} // namespace Request
} // namespace DTF

#endif // DTF_REQUEST_PROGRAMADDREQUEST_HPP
