#include <QApplication>
#include <QTimer>
#include "Core.hpp"

using namespace DTF;

int main(int argc, char *argv[])
{
  QApplication a(argc, argv);

  Core core;
  QTimer::singleShot(0, &core, &Core::bootstrap);

  return a.exec();
}
