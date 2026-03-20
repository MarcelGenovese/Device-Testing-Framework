#ifndef DTF_REQUEST_PROGRAMCODEREQUEST_HPP
#define DTF_REQUEST_PROGRAMCODEREQUEST_HPP

#include "Request.hpp"
#include "Model/ProgramModel.hpp"

namespace DTF {
namespace Request {

class ProgramCodeRequest : public Request
{
public:
    ProgramCodeRequest(Model::ProgramModel model);
};

} // namespace Request
} // namespace DTF

#endif // DTF_REQUEST_PROGRAMCODEREQUEST_HPP
