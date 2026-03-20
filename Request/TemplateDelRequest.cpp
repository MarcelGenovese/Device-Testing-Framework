#include "TemplateDelRequest.hpp"

namespace DTF {
namespace Request {

TemplateDelRequest::TemplateDelRequest(Model::TemplateModel &interface)
    : Request(Request::getRequestType("TemplateDelRequest"))
{
    setModel(interface);
}

} // namespace Request
} // namespace DTF
