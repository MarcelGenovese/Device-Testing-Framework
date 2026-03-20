#ifndef DTF_REQUEST_TEMPLATECODEREQUEST_HPP
#define DTF_REQUEST_TEMPLATECODEREQUEST_HPP

#include "Request.hpp"
#include "Model/TemplateModel.hpp"

namespace DTF {
namespace Request {

class TemplateCodeRequest : public Request
{
public:
    TemplateCodeRequest(Model::TemplateModel model);
};

} // namespace Request
} // namespace DTF

#endif // DTF_REQUEST_TEMPLATECODEREQUEST_HPP
