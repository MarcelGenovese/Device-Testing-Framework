#ifndef SCRIPT_HPP
#define SCRIPT_HPP

#include <QObject>
#include <QList>
#include <QThread>
#include <QMutexLocker>
#include "Model/ProgramModel.hpp"
#include "Model/InterfaceModel.hpp"
#include <QtScript/QScriptEngine>
#include "Request/InterfaceSignalRequest.hpp"
#include "Model/InterfaceSignalModel.hpp"

namespace DTF {

class Script : public QObject
{
    Q_OBJECT
public:
    explicit Script(QObject *parent = 0);
    ~Script();

    QScriptEngine *engine();

    bool loadProgram(Model::ProgramModel &program);
    bool unloadProgram();
    QString lastError();

    QScriptValue result();

    Model::ProgramModel &programModel();

    static QScriptValue scriptInclude(QScriptContext *context, QScriptEngine *engine);
    static QScriptValue scriptIncludeIface(QScriptContext *context, QScriptEngine *engine);
    static QScriptValue send(QScriptContext *context, QScriptEngine *engine);
    static QScriptValue signalCatch(QScriptContext *context, QScriptEngine *engine);

    static QScriptValue scriptSleep(QScriptContext *context, QScriptEngine *engine);
    static QScriptValue scriptSleepMs(QScriptContext *context, QScriptEngine *engine);
    static QScriptValue printRedirection(QScriptContext *context, QScriptEngine *engine);

    static QScriptValue initials(QScriptContext *context, QScriptEngine *engine);
    static QScriptValue firstName(QScriptContext *context, QScriptEngine *engine);
    static QScriptValue lastName(QScriptContext *context, QScriptEngine *engine);

    static Script *instance();

    Model::InterfaceModel currentIface();
    QList<Request::InterfaceSignalRequest> &currentRequests();
    void setCurrentIface(Model::InterfaceModel model);
    void addCurrentSend(Request::InterfaceSignalRequest request);

    QMutex *mutex();
    QMutex *signalMutex();

signals:
    void programLoaded();
    void programUnloaded();
    void programPaused();
    void programStopped();
    void programStarted();
    void programException();
    void interfaceChanged();
    void interfaceSend();
    void scriptPrint(QString text);

public slots:
    bool stopProgram();
    bool pauseProgram();
    bool startProgram();

private slots:
    void engineEval();
    void engineStop();

private:
    QString m_lastError;
    Model::ProgramModel m_currentProgram;

    QScriptEngine *m_engine;
    QScriptValue m_scriptResult;

    static Script *m_instance;

    QThread m_thread;
    QMutex  m_mutex;
    QMutex  m_signalMutex;

    void setupEngine();

    Model::InterfaceModel m_currentIface;
    QList<Request::InterfaceSignalRequest> m_request;


};

} /* Namespace DTF */

#endif // SCRIPT_HPP
