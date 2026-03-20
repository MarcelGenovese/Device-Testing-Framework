#ifndef SETTINGS_HPP
#define SETTINGS_HPP

#include <QFile>
#include <QDataStream>
#include <QApplication>
#include <QDebug>

namespace MG {
namespace Qt {

class Settings
{
public:
  Settings();

  template<class T> static bool saveObject(QString key, T &object)
  {
    // Try to create application settings directory
    if(!applicationDirExists() && ! createApplicationDir())
      return false;

    QFile file(getApplicationSettingsDirectory() + key + ".dat");
    if(!file.open(QFile::WriteOnly)) {
      qDebug() << "Cannot open file for write." + file.fileName();
      return false;
    }

    QDataStream data(&file);
    data.setVersion(QDataStream::Qt_5_5);

    data << object;

    return true;
  }

  template<class T> static bool loadObject(QString key, T &object)
  {
    QFile file(getApplicationSettingsDirectory() + key + ".dat");
    if(!file.open(QFile::ReadOnly)) {
      qDebug() << "Cannot open file for read." + file.fileName();
      return false;
    }

    QDataStream data(&file);
    data.setVersion(QDataStream::Qt_5_5);

    data >> object;

    return true;
  }

private:
  static bool applicationDirExists();
  static bool createApplicationDir();

  static QString getApplicationSettingsDirectory();
  static QString getApplicationId();
  static QString getSettingsDir();
};

} // namespace Qt
} // Namespace MG

#endif // SETTINGS_HPP
