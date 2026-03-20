#include "InterfaceDelRequest.hpp"

namespace DTF {
namespace Request {

InterfaceDelRequest::InterfaceDelRequest(Model::InterfaceModel &interface)
    : Request(Request::getRequestType("InterfaceDelRequest"))
{
    setModel(interface);
}

} // namespace Request
} // namespace DTF
