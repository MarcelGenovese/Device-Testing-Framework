#include "InterfaceDeleteRequest.hpp"

namespace DTF {
namespace Request {

InterfaceDeleteRequest::InterfaceDeleteRequest(Model::InterfaceModel &interface)
    : Request(Request::getRequestType("InterfaceDeleteRequest"))
{
    setModel(interface);
}

} // namespace Request
} // namespace DTF
