#include "InterfaceCodeRequest.hpp"

namespace DTF {
namespace Request {

InterfaceCodeRequest::InterfaceCodeRequest(Model::InterfaceModel &interface)
    : Request(Request::getRequestType("InterfaceCodeRequest"))
{
    setModel(interface);
}

} // namespace Request
} // namespace DTF
