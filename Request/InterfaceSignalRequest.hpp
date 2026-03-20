#ifndef DTF_REQUEST_INTERFACESIGNALREQUEST_HPP
#define DTF_REQUEST_INTERFACESIGNALREQUEST_HPP

#include "Request.hpp"
#include "Model/InterfaceSignalModel.hpp"

namespace DTF {
namespace Request {

class InterfaceSignalRequest : public Request
{
public:
    InterfaceSignalRequest(Model::InterfaceSignalModel signal);
};

} // namespace Request
} // namespace DTF

#endif // DTF_REQUEST_INTERFACESIGNALREQUEST_HPP
