#include "InterfaceCodeRequest.hpp"

namespace DTF {
namespace Request {

InterfaceCodeRequest::InterfaceCodeRequest(Model::InterfaceModel model)
    : Request(Request::getRequestType("InterfaceCodeRequest"))
{
    setModel(model);
}

} // namespace Request
} // namespace DTF
