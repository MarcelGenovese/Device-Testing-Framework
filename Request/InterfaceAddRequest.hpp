#ifndef DTF_REQUEST_INTERFACEADDREQUEST_HPP
#define DTF_REQUEST_INTERFACEADDREQUEST_HPP

#include "Request.hpp"
#include "Model/InterfaceModel.hpp"

namespace DTF {
namespace Request {

class InterfaceAddRequest : public Request
{
public:
    InterfaceAddRequest(Model::InterfaceModel &iface);
};

} // namespace Request
} // namespace DTF

#endif // DTF_REQUEST_INTERFACEADDREQUEST_HPP
