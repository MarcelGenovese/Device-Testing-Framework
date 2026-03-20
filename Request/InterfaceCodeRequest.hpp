#ifndef DTF_REQUEST_INTERFACECODEREQUEST_HPP
#define DTF_REQUEST_INTERFACECODEREQUEST_HPP

#include "Request.hpp"
#include "Model/InterfaceModel.hpp"

namespace DTF {
namespace Request {

class InterfaceCodeRequest : public Request
{
public:
    InterfaceCodeRequest(Model::InterfaceModel model);
};

} // namespace Request
} // namespace DTF

#endif // DTF_REQUEST_INTERFACECODEREQUEST_HPP
