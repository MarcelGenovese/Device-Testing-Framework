#include "Console.hpp"
#include <QObject>
#include <QDebug>
namespace DTF {



Console::Console()
{

}



Console::ParseReturnType Console::init()
{
  m_parser.setSingleDashWordOptionMode(QCommandLineParser::ParseAsLongOptions);
  m_parser.addPositionalArgument("config", QObject::tr("Initial configuration file."));

  const QCommandLineOption helpOption = m_parser.addHelpOption();
  const QCommandLineOption versionOption = m_parser.addVersionOption();

  if(!m_parser.parse(qApp->arguments()))
    return error(ERR, "Unknown error");

  if (m_parser.isSet(versionOption)) {
    //m_parser.showVersion();
    return error(VERSION_REQUESTED);
  }

  if (m_parser.isSet(helpOption)) {
    m_parser.showHelp();
    return error(HELP_REQUESTED);
  }

  QStringList positionalArguments = m_parser.positionalArguments();
  if(positionalArguments.isEmpty())
    return error(PARAM_MISSING, "Argument missing");
  else
  {
    m_configFileName = positionalArguments[0];
  }

  return OK;
}



QString Console::configFileName() const
{
  return m_configFileName;
}



QString Console::lastError()
{
  return m_lastError;
}



Console::ParseReturnType Console::error(Console::ParseReturnType type, const QString msg)
{
  m_lastError = msg;
  return type;
}


} // namespace DTF

