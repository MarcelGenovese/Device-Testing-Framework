#include "InterfaceAddRequest.hpp"

namespace DTF {
namespace Request {

InterfaceAddRequest::InterfaceAddRequest(Model::InterfaceModel &interface)
    : Request(Request::getRequestType("InterfaceAddRequest"))
{
    setModel(interface);
}

} // namespace Request
} // namespace DTF
