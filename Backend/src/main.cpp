#include <QCoreApplication>
#include <QTimer>
#include "Core.hpp"

using namespace DTF;

int main(int argc, char *argv[])
{
  QCoreApplication a(argc, argv);

  Core core;
  core.bootstrap();
  //QTimer::singleShot(0, &core, &Core::bootstrap);

  return a.exec();
}
