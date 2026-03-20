#include "Script.hpp"
#include "Core.hpp"

#include <QtScript/QScriptSyntaxCheckResult>
#include "Request/ScriptExceptionRequest.hpp"
#include <QScriptContext>

namespace DTF {

Script *Script::m_instance = 0;

Script::Script(QObject *parent) : QObject(parent)
{
    // Bind import function into engine
    m_engine = new QScriptEngine();
    setupEngine();
    moveToThread(&m_thread);

    connect(&m_thread, &QThread::started,  this, &Script::engineEval);
    connect(&m_thread, &QThread::finished, this, &Script::engineStop);

    m_instance = this;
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

        // Init objects and functions here
        foreach(auto device, CORE->devices().getDevices()) {
            QScriptValue deviceObj = m_engine->newQObject(device->getDriver()->getQObject());
            m_engine->globalObject().setProperty(device->getConfig().key(), deviceObj);
        }

        // Init reporting object
        QScriptValue reportObj = m_engine->newQObject(&CORE->report());
        m_engine->globalObject().setProperty("REPORT", reportObj);

        // Install script print redirection function
        m_engine->globalObject().setProperty("print", m_engine->newFunction(&Script::printRedirection));

        emit programLoaded();

        Model::InterfaceModel iface = CORE->data().findInterfaceByName("default_not_running");
        iface.setCode(CORE->data().getInterfaceCodeById(iface.id()));
        setCurrentIface(iface);
        emit interfaceChanged();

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

    delete m_engine;
    m_engine = new QScriptEngine();
    setupEngine();

    emit programUnloaded();

    Model::InterfaceModel iface = CORE->data().findInterfaceByName("default_not_loaded");
    iface.setCode(CORE->data().getInterfaceCodeById(iface.id()));
    setCurrentIface(iface);
    emit interfaceChanged();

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

    QString moduleCode = CORE->data().getModuleCodeByName(moduleName);

    QScriptContext *currentContext = instance()->m_engine->currentContext();
    QScriptContext *parent = currentContext->parentContext();

    if(parent!=0)
    {
      currentContext->setActivationObject(currentContext->parentContext()->activationObject());
      currentContext->setThisObject(currentContext->parentContext()->thisObject());
    }

    if(moduleCode.isEmpty()) {
        currentContext->parentContext()->throwError(QScriptContext::UnknownError, "Module not found or trying to load a empty module: " + moduleName);
        return QScriptValue();;
    }
    instance()->m_engine->evaluate(moduleCode);

    if(!instance()->m_engine->hasUncaughtException()) {

    }

    return QScriptValue();
}

QScriptValue Script::scriptIncludeIface(QScriptContext *context, QScriptEngine *engine)
{
    QString ifaceTitle = context->argument(0).toString();
    Model::InterfaceModel iface = CORE->data().findInterfaceByName(ifaceTitle);
    iface.setCode(CORE->data().getInterfaceCodeById(iface.id()).toLatin1());

    m_instance->setCurrentIface(iface);

    emit m_instance->interfaceChanged();

    return QScriptValue();
}

QScriptValue Script::send(QScriptContext *context, QScriptEngine *engine)
{
    QString objectName = context->argument(0).toString();
    QString property = context->argument(1).toString();
    QString value = context->argument(2).toString();

    Model::InterfaceSignalModel signal;
    signal.setObject(objectName);
    signal.setType("property");
    signal.setProperty(property);
    signal.setParam(value);

    Request::InterfaceSignalRequest request(signal);

    QMutexLocker lock(m_instance->signalMutex());
    m_instance->addCurrentSend(request);
    lock.unlock();
    emit m_instance->interfaceSend();

    return QScriptValue();
}

QScriptValue Script::signalCatch(QScriptContext *context, QScriptEngine *engine)
{
    QMutexLocker lock(Script::instance()->signalMutex());

    QString type = "default";
    QString objectName = context->argument(0).toString();
    if(context->argumentCount() >= 2)
        type = context->argument(1).toString();
    QString value;

    auto signalCache = CORE->frontend().signalCache();
    for(int i = 0; i < signalCache->count(); i++) {
        Model::InterfaceSignalModel model = signalCache->at(i);
        if(model.object() == objectName &&
                model.type() == type) {
            value = model.param().toString();
            signalCache->removeAt(i);

            return value;
        }
    }

    return false;
}

QScriptValue Script::scriptSleep(QScriptContext *context, QScriptEngine *engine)
{
    quint32 timeout = context->argument(0).toUInt32();
    m_instance->thread()->sleep(timeout);

    return true;
}

QScriptValue Script::scriptSleepMs(QScriptContext *context, QScriptEngine *engine)
{
    quint32 timeout = context->argument(0).toUInt32();
    m_instance->thread()->msleep(timeout);

    return true;
}

QScriptValue Script::printRedirection(QScriptContext *context, QScriptEngine *engine)
{
    QMutexLocker lock(Script::instance()->signalMutex());
    QString text = context->argument(0).toString();

    emit Script::instance()->scriptPrint(text);

    return QScriptValue();
}

QScriptValue Script::initials(QScriptContext *context, QScriptEngine *engine)
{
    auto session = CORE->data().findValidMasterSession();
    return session.account().initials();
}

QScriptValue Script::firstName(QScriptContext *context, QScriptEngine *engine)
{
    auto session = CORE->data().findValidMasterSession();
    return session.account().firstName();
}

QScriptValue Script::lastName(QScriptContext *context, QScriptEngine *engine)
{
    auto session = CORE->data().findValidMasterSession();
    return session.account().lastName();
}

Script *Script::instance()
{
    return m_instance;
}

Model::InterfaceModel Script::currentIface()
{
    return m_currentIface;
}

QList<Request::InterfaceSignalRequest>& Script::currentRequests()
{
    return m_request;
}

void Script::setCurrentIface(Model::InterfaceModel model)
{
    m_currentIface = model;
}

void Script::addCurrentSend(Request::InterfaceSignalRequest request)
{
    m_request << request;
}

QMutex *Script::mutex()
{
    return &m_mutex;
}

QMutex *Script::signalMutex()
{
    return &m_signalMutex;
}

bool Script::stopProgram()
{
    QMutexLocker lock(&m_mutex);
    QMutexLocker lock2(&m_signalMutex);
    m_engine->abortEvaluation();
    m_thread.quit();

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

    Model::InterfaceModel iface = CORE->data().findInterfaceByName("default_not_running");
    iface.setCode(CORE->data().getInterfaceCodeById(iface.id()));
    setCurrentIface(iface);
    emit interfaceChanged();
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

    QScriptValue funcIncludeIface = m_engine->newFunction(scriptIncludeIface, 1);
    m_engine->globalObject().setProperty("includeIface", funcIncludeIface);

    QScriptValue funcSend = m_engine->newFunction(send, 1);
    m_engine->globalObject().setProperty("send", funcSend);

    QScriptValue funcSignal = m_engine->newFunction(signalCatch, 1);
    m_engine->globalObject().setProperty("signalCatch", funcSignal);

    QScriptValue funcSleep = m_engine->newFunction(scriptSleep, 1);
    m_engine->globalObject().setProperty("scriptSleep", funcSleep);

    QScriptValue funcMSleep = m_engine->newFunction(scriptSleepMs, 1);
    m_engine->globalObject().setProperty("scriptSleepMs", funcMSleep);

    QScriptValue funcInitials = m_engine->newFunction(initials, 1);
    m_engine->globalObject().setProperty("initials", funcInitials);

    QScriptValue funcLastName = m_engine->newFunction(lastName, 1);
    m_engine->globalObject().setProperty("lastName", funcLastName);

    QScriptValue funcFirstName = m_engine->newFunction(firstName, 1);
    m_engine->globalObject().setProperty("firstName", funcFirstName);
}

} /* Namespace DTF */
