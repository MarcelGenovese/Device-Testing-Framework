#ifndef DTF_REQUEST_TEMPLATEADDREQUEST_HPP
#define DTF_REQUEST_TEMPLATEADDREQUEST_HPP

#include "Request.hpp"
#include "Model/TemplateModel.hpp"

namespace DTF {
namespace Request {

class TemplateAddRequest : public Request
{
public:
    TemplateAddRequest(Model::TemplateModel &iface);
};

} // namespace Request
} // namespace DTF

#endif // DTF_REQUEST_TEMPLATEADDREQUEST_HPP
