#include "InterfaceSaveRequest.hpp"

namespace DTF {
namespace Request {

InterfaceSaveRequest::InterfaceSaveRequest(Model::InterfaceModel &interface)
    : Request(Request::getRequestType("InterfaceSaveRequest"))
{
    setModel(interface);
}

} // namespace Request
} // namespace DTF
