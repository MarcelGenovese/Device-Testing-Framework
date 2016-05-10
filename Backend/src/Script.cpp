#include "Script.hpp"

namespace DTF {

Script::Script(QObject *parent) : QObject(parent)
{

}

bool Script::loadProgram(Model::ProgramModel &program)
{
    m_lastError = "Not implemented yet.";

    return false;
}

bool Script::unloadProgram()
{
    m_lastError = "Not implemented yet.";

    m_currentProgramCode.clear();
    unloadModules();

    return false;
}

bool Script::unloadModules()
{
    m_modulesLoaded.clear();

    return true;
}

QString Script::lastError()
{
    QString error = m_lastError;
    m_lastError.clear();

    return error;
}

bool Script::stopProgram()
{
    m_lastError = "Not implemented yet.";
    return false;
}

bool Script::pauseProgram()
{
    m_lastError = "Not implemented yet.";
    return false;
}

bool Script::startProgram()
{
    m_lastError = "Not implemented yet.";
    return false;
}

} /* Namespace DTF */
