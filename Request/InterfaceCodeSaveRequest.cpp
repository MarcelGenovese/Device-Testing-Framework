#include "InterfaceCodeSaveRequest.hpp"

namespace DTF {
namespace Request {

InterfaceCodeSaveRequest::InterfaceCodeSaveRequest(Model::InterfaceModel model)
    : Request(Request::getRequestType("InterfaceCodeSaveRequest"))
{
    setModel(model);
}

} // namespace Request
} // namespace DTF
