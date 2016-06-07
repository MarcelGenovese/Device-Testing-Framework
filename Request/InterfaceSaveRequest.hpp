#ifndef DTF_REQUEST_INTERFACESAVEREQUEST_HPP
#define DTF_REQUEST_INTERFACESAVEREQUEST_HPP

#include "Request.hpp"
#include "Model/InterfaceModel.hpp"

namespace DTF {
namespace Request {

class InterfaceSaveRequest : public Request
{
public:
    InterfaceSaveRequest(Model::InterfaceModel &interface);
};

} // namespace Request
} // namespace DTF

#endif // DTF_REQUEST_INTERFACESAVEREQUEST_HPP
