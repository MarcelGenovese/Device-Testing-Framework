#ifndef DTF_REQUEST_INTERFACECODESAVEREQUEST_HPP
#define DTF_REQUEST_INTERFACECODESAVEREQUEST_HPP

#include "Request.hpp"
#include "Model/InterfaceModel.hpp"

namespace DTF {
namespace Request {

class InterfaceCodeSaveRequest : public Request
{
public:
    InterfaceCodeSaveRequest(Model::InterfaceModel model);
};

} // namespace Request
} // namespace DTF

#endif // DTF_REQUEST_INTERFACECODESAVEREQUEST_HPP
