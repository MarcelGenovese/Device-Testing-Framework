#ifndef DTF_REQUEST_TEMPLATEDELREQUEST_HPP
#define DTF_REQUEST_TEMPLATEDELREQUEST_HPP

#include "Request.hpp"
#include "Model/TemplateModel.hpp"

namespace DTF {
namespace Request {

class TemplateDelRequest : public Request
{
public:
    TemplateDelRequest(Model::TemplateModel &interface);
};

} // namespace Request
} // namespace DTF

#endif // DTF_REQUEST_TEMPLATEDELREQUEST_HPP
