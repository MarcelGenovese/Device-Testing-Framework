#ifndef DTF_REQUEST_TEMPLATESAVREQUEST_HPP
#define DTF_REQUEST_TEMPLATESAVREQUEST_HPP

#include "Request.hpp"
#include "Model/TemplateModel.hpp"

namespace DTF {
namespace Request {

class TemplateSavRequest : public Request
{
public:
    TemplateSavRequest(Model::TemplateModel &interface);
};

} // namespace Request
} // namespace DTF

#endif // DTF_REQUEST_TEMPLATESAVREQUEST_HPP
