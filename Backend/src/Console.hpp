#ifndef DTF_CONSOLE_HPP
#define DTF_CONSOLE_HPP

#include <QCommandLineParser>
#include <QCommandLineOption>

namespace DTF {

class Console
{
public:
  Console();

  enum ParseReturnType
  {
      OK,
      ERR,
      HELP_REQUESTED,
      VERSION_REQUESTED,
      PARAM_MISSING
  };

  ParseReturnType init();

  QString configFileName() const;

  QString lastError();

private:
  QCommandLineParser m_parser;
  QString m_configFileName;
  QString m_lastError;
  ParseReturnType error(ParseReturnType type, const QString msg = "");
};

} // namespace DTF

#endif // DTF_CONSOLE_HPP
