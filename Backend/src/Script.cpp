#include "Script.hpp"
#include "Core.hpp"

#include <QtScript/QScriptSyntaxCheckResult>

namespace DTF {

Script::Script(QObject *parent) : QObject(parent)
{
    // Bind import function into engine
}

bool Script::loadProgram(Model::ProgramModel &program)
{
    m_lastError = "Not implemented yet.";

    // Look if program exists
    if(CORE->data().findProgramByName(program.name()).isEmpty()) {
        m_lastError = "Program not found";
        return false;
    }

    // Load program code
    QString code = CORE->data().getProgramCodeById(program.id());
    if(code.isEmpty()) {
        m_lastError = "Program code empty";
        return false;
    }

    QScriptSyntaxCheckResult result =  m_engine.checkSyntax(code);
    if(result.state() != QScriptSyntaxCheckResult::Valid) {
        m_lastError = "Syntax error";

        // Send syntax error request to frontend here !!!!!

        return false;
    }

    return true;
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
