#ifndef DTF_REQUEST_RENDERINTERFACEREQUEST_HPP
#define DTF_REQUEST_RENDERINTERFACEREQUEST_HPP

#include "Request.hpp"
#include "Model/InterfaceModel.hpp"

namespace DTF {
namespace Request {

class RenderInterfaceRequest : public Request
{
public:
    RenderInterfaceRequest(Model::InterfaceModel iface);
};

} // namespace Request
} // namespace DTF

#endif // DTF_REQUEST_RENDERINTERFACEREQUEST_HPP
