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
    QString date;
    date = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");

    Model::LogModel log;

    log.setText(QString("[") + date + "] " + msg);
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

