#include "RenderInterfaceRequest.hpp"

namespace DTF {
namespace Request {

RenderInterfaceRequest::RenderInterfaceRequest(Model::InterfaceModel iface)
    :Request(Request::getRequestType("RenderInterfaceRequest"))
{
    setModel(iface);
}

} // namespace Request
} // namespace DTF
