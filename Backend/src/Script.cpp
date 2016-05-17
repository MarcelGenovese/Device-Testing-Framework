#include "Script.hpp"
#include "Core.hpp"

#include <QtScript/QScriptSyntaxCheckResult>
#include "Request/ScriptExceptionRequest.hpp"

namespace DTF {

Script::Script(QObject *parent) : QObject(parent)
{
    // Bind import function into engine
    m_engine = new QScriptEngine();
    setupEngine();
    moveToThread(&m_thread);

    connect(&m_thread, &QThread::started,  this, &Script::engineEval);
    connect(&m_thread, &QThread::finished, this, &Script::engineStop);
}

Script::~Script()
{
    m_thread.quit();
    delete m_engine;
}

QScriptEngine *Script::engine()
{
    return m_engine;
}

bool Script::loadProgram(Model::ProgramModel &program)
{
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

    QScriptSyntaxCheckResult result =  m_engine->checkSyntax(code);
    if(result.state() != QScriptSyntaxCheckResult::Valid) {
        m_lastError = "Syntax error";

        // Send syntax error request to frontend here !!!!!

        return false;
    }

    if(m_engine->canEvaluate(code))
    {
        program.setCode(code);
        m_currentProgram = program;

        emit programLoaded();

        return true;
    }

    return false;
}

bool Script::unloadProgram()
{
    if(m_engine->isEvaluating()) {
        m_lastError = "Cannot unload. Program is still running.";
        return false;
    }

    m_currentProgram = Model::ProgramModel();
    unloadModules();

    delete m_engine;
    m_engine = new QScriptEngine();
    setupEngine();

    emit programUnloaded();

    return true;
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

QScriptValue Script::result()
{
    auto result = m_scriptResult;
    m_scriptResult = QScriptValue();
    return result;
}

Model::ProgramModel &Script::programModel()
{
    return m_currentProgram;
}

QScriptValue Script::scriptInclude(QScriptContext *context, QScriptEngine *engine)
{
    QString moduleName = context->argument(0).toString();
    qDebug() << "Import requested: " + moduleName;

    return QScriptValue();
}

bool Script::stopProgram()
{
    m_engine->abortEvaluation();
    m_thread.quit();
    m_thread.wait(3000);

    emit programStopped();

    return true;
}

bool Script::pauseProgram()
{
    m_lastError = "Not implemented yet.";
    return false;
}

bool Script::startProgram()
{
    m_thread.start();
    emit programStarted();
    return true;
}

void Script::engineEval()
{
    m_scriptResult = m_engine->evaluate(m_currentProgram.code());
    m_thread.quit();
}

void Script::engineStop()
{
    // Handle exceptions here !
    if(m_engine->hasUncaughtException()) {
        emit programException();
    }

    emit programStopped();
}

void Script::setupEngine()
{
    QScriptValue funcInclude = m_engine->newFunction(scriptInclude, 1);
    m_engine->globalObject().setProperty("include", funcInclude);
}

} /* Namespace DTF */
