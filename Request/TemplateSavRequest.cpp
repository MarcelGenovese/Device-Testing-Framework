#include "TemplateSavRequest.hpp"

namespace DTF {
namespace Request {

TemplateSavRequest::TemplateSavRequest(Model::TemplateModel &interface)
    : Request(Request::getRequestType("TemplateSavRequest"))
{
    setModel(interface);
}

} // namespace Request
} // namespace DTF
