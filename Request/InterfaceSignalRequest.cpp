#include "InterfaceSignalRequest.hpp"

namespace DTF {
namespace Request {

InterfaceSignalRequest::InterfaceSignalRequest(Model::InterfaceSignalModel signal)
    : Request(Request::getRequestType("InterfaceSignalRequest"))
{
    setModel(signal);
}

} // namespace Request
} // namespace DTF
