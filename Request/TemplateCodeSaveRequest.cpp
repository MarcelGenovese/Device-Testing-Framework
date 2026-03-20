#include "TemplateCodeSaveRequest.hpp"

namespace DTF {
namespace Request {

TemplateCodeSaveRequest::TemplateCodeSaveRequest(Model::TemplateModel model)
    : Request(Request::getRequestType("TemplateCodeSaveRequest"))
{
    setModel(model);
}

} // namespace Request
} // namespace DTF
