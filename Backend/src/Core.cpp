#include "Core.hpp"

namespace DTF
{



Core::Core(QObject *parent)
  : QObject(parent)
{
  connect(&m_log, &Log::fatalRaised, this, &Core::exit);
}



void Core::bootstrap()
{
  // Initialize console object
  switch(m_console.init()) {
    case Console::ERROR:
    case Console::PARAM_MISSING:
      log().fatal("[Console] " + m_console.lastError());
      break;

    case Console::HELP_REQUESTED:
    case Console::VERSION_REQUESTED:
      quit();

    case Console::OK:
      ;
  }

  // Load configuration

  // Initalize log objects

}



void Core::quit()
{
  qApp->quit();
}



void Core::exit(int returnCode)
{
  qApp->exit(returnCode);
}



Data &Core::data()
{
  return m_data;
}



Log &Core::log()
{
  return m_log;
}



Console &Core::console()
{
  return m_console;
}



Frontend &Core::frontend()
{
  return m_frontend;
}



} // Namespace DTF
