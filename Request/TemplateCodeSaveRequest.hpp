#ifndef DTF_REQUEST_TEMPLATECODESAVEREQUEST_HPP
#define DTF_REQUEST_TEMPLATECODESAVEREQUEST_HPP

#include "Request.hpp"
#include "Model/TemplateModel.hpp"

namespace DTF {
namespace Request {

class TemplateCodeSaveRequest : public Request
{
public:
    TemplateCodeSaveRequest(Model::TemplateModel model);
};

} // namespace Request
} // namespace DTF

#endif // DTF_REQUEST_TEMPLATECODESAVEREQUEST_HPP
