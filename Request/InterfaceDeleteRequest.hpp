#ifndef DTF_REQUEST_INTERFACEDELETEREQUEST_HPP
#define DTF_REQUEST_INTERFACEDELETEREQUEST_HPP

#include "Request.hpp"
#include "Model/InterfaceModel.hpp"

namespace DTF {
namespace Request {

class InterfaceDeleteRequest : public Request
{
public:
    InterfaceDeleteRequest(Model::InterfaceModel &interface);
};

} // namespace Request
} // namespace DTF

#endif // DTF_REQUEST_INTERFACEDELETEREQUEST_HPP
