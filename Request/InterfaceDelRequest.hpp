#ifndef DTF_REQUEST_INTERFACEDELREQUEST_HPP
#define DTF_REQUEST_INTERFACEDELREQUEST_HPP

#include "Request.hpp"
#include "Model/InterfaceModel.hpp"

namespace DTF {
namespace Request {

class InterfaceDelRequest : public Request
{
public:
    InterfaceDelRequest(Model::InterfaceModel &iface);
};

} // namespace Request
} // namespace DTF

#endif // DTF_REQUEST_INTERFACEDELREQUEST_HPP
