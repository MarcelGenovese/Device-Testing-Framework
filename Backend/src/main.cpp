#include <QCoreApplication>
#include <QTimer>
#include "Core.hpp"

#include "signal.h"



using namespace DTF;



bool sigIntArrived = false;



void catchedSignals(int sigNo)
{
    switch(sigNo)
    {
        case SIGINT:
        if(!sigIntArrived) {
            sigIntArrived = true;
            CORE->log().fatal("[MAIN] SIGINT received.");
        }
        break;
    }
}



void initSignalHandler()
{
    signal(SIGINT, catchedSignals);
}



int main(int argc, char *argv[])
{
  QCoreApplication a(argc, argv);

  Core core;
  QTimer::singleShot(0, &core, &Core::bootstrap); // EventLoop required for exit
                                                  // and quit slots to work.
  // Connect signal handler
  QObject::connect(&core, &Core::postBootstrap, initSignalHandler);

  return a.exec();
}
