#include "Net.hpp"
#include "Request/DebugLogRequest.hpp"
#include "Model/LogModel.hpp"
#include "../Core.hpp"

namespace DTF {
namespace LogDriver {

Net::Net(const ConfigChild& config)
{
    Q_UNUSED(config);
}

bool Net::log(const QString &msg, ILogDriver::MessagePriority priority, const QMap<QString, QVariant> &params)
{
    Model::LogModel log;

    log.setText(msg);
    log.setPriority(priority);

    Request::DebugLogRequest request(log);

    CORE->frontend().sendLog(request);

    return true;
}

void Net::destroy()
{
    delete this;
}

} // namespace LogDriver
} // namespace DTF

