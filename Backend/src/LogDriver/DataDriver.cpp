#include "DataDriver.hpp"
#include "../Core.hpp"
#include "Model/LogModel.hpp"

namespace DTF {
namespace LogDriver {

DataDriver::DataDriver(const ConfigChild &config)
{
    Q_UNUSED(config)
}

bool DataDriver::log(const QString &msg, ILogDriver::MessagePriority priority, const QMap<QString, QVariant> &params)
{
    Model::LogModel log;
    log.setAccount(params["account"].value<Model::AccountModel>());
    log.setPriority(priority);
    log.setText(msg);

    CORE->data().addLog(log);

    return true;
}

void DataDriver::destroy()
{
    delete this;
}

} // namespace LogDriver
} // namespace DTF

