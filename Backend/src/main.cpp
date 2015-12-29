#include <QCoreApplication>
#include <QTimer>
#include "Core.hpp"

using namespace DTF;

int main(int argc, char *argv[])
{
  QCoreApplication a(argc, argv);

  Core core;
  //core.bootstrap();
  QTimer::singleShot(0, &core, &Core::bootstrap); // EventLoop required for exit
                                                  // and quit slots to work.

  return a.exec();
}
