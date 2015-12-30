#include "Dcu4Driver.hpp"
#include "../Core.hpp"

namespace DTF {
namespace DeviceDriver {



Dcu4Driver::Dcu4Driver(ConfigChild config)
    :m_config(config)
{
  // SSH Test
  /*QString user = config["user"].value().toString();
  QString pass = config["pass"].value().toString();
  QString host = config["host"].value().toString();
  int port = config["port"].value().toInt();

  SSHClient ssh(user, pass, host, port);
  if(!ssh.connect()) {
     qDebug() << ssh.error();
     return;
  }

  if(!ssh.auth()) {
    qDebug() << ssh.error();
    return;
  }

  while(1) {
      if(ssh.channelOpen()) {
          if(ssh.connected() && ssh.exec("echo hallo"))
              qDebug() << ssh.data();
          ssh.channelClose();
      } else {
        qDebug() << ssh.error();
        return;
      }
  }

  ssh.disconnect();*/

    //qDebug() << getConfig()["map"]["di01"].value();
}



ConfigChild &Dcu4Driver::getConfig()
{
    return m_config;
}



void Dcu4Driver::destroy()
{
    delete this;
}



} // namespace DeviceDriver
} // namespace DTF

