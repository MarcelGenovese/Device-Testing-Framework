#include "Settings.hpp"

#include <QStandardPaths>
#include <QDir>

namespace MG {
namespace Qt {

Settings::Settings()
{

}

bool Settings::applicationDirExists()
{
  QDir dir(getApplicationSettingsDirectory());

  return dir.exists();
}

bool Settings::createApplicationDir()
{
  QDir dir(getSettingsDir());

  return dir.mkdir("." + getApplicationId());
}

QString Settings::getApplicationSettingsDirectory()
{
  return getSettingsDir() + "." + getApplicationId() + "/";
}

QString Settings::getApplicationId()
{
  return QCoreApplication::organizationName().replace(" ", "") +
    "_" +
    QCoreApplication::applicationName().replace(" ", "");
}

QString Settings::getSettingsDir()
{
  return QStandardPaths::locate(QStandardPaths::HomeLocation, QString(), QStandardPaths::LocateDirectory);
}

} // namespace Qt
} // Namespace MG
