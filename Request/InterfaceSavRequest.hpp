#ifndef DTF_REQUEST_INTERFACESAVREQUEST_HPP
#define DTF_REQUEST_INTERFACESAVREQUEST_HPP

#include "Request.hpp"
#include "Model/InterfaceModel.hpp"

namespace DTF {
namespace Request {

class InterfaceSavRequest : public Request
{
public:
    InterfaceSavRequest(Model::InterfaceModel &iface);
};

} // namespace Request
} // namespace DTF

#endif // DTF_REQUEST_INTERFACESAVREQUEST_HPP
