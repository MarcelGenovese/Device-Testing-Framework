#ifndef SCRIPT_HPP
#define SCRIPT_HPP

#include <QObject>
#include <QList>
#include <QThread>
#include "Model/ProgramModel.hpp"
#include <QtScript/QScriptEngine>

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
    bool unloadModules();

    QString lastError();

    QScriptValue result();

    Model::ProgramModel &programModel();

    static QScriptValue scriptInclude(QScriptContext *context, QScriptEngine *engine);

signals:
    void programLoaded();
    void programUnloaded();
    void programPaused();
    void programStopped();
    void programStarted();
    void programException();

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
    QList<Model::ProgramModel> m_modulesLoaded;

    QScriptEngine *m_engine;
    QScriptValue m_scriptResult;

    QThread m_thread;

    void setupEngine();


};

} /* Namespace DTF */

#endif // SCRIPT_HPP
