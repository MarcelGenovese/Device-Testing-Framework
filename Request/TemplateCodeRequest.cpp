#include "TemplateCodeRequest.hpp"

namespace DTF {
namespace Request {

TemplateCodeRequest::TemplateCodeRequest(Model::TemplateModel model)
    : Request(Request::getRequestType("TemplateCodeRequest"))
{
    setModel(model);
}

} // namespace Request
} // namespace DTF
