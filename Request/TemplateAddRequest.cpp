#include "TemplateAddRequest.hpp"

namespace DTF {
namespace Request {

TemplateAddRequest::TemplateAddRequest(Model::TemplateModel &interface)
    : Request(Request::getRequestType("TemplateAddRequest"))
{
    setModel(interface);
}

} // namespace Request
} // namespace DTF
