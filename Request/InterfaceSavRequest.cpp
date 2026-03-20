#include "InterfaceSavRequest.hpp"

namespace DTF {
namespace Request {

InterfaceSavRequest::InterfaceSavRequest(Model::InterfaceModel &interface)
    : Request(Request::getRequestType("InterfaceSavRequest"))
{
    setModel(interface);
}

} // namespace Request
} // namespace DTF
