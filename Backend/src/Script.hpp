#ifndef SCRIPT_HPP
#define SCRIPT_HPP

#include <QObject>
#include <QList>
#include "Model/ProgramModel.hpp"
#include <QtScript/QScriptEngine>

namespace DTF {

class Script : public QObject
{
    Q_OBJECT
public:
    explicit Script(QObject *parent = 0);

    bool loadProgram(Model::ProgramModel &program);
    bool unloadProgram();
    bool unloadModules();

    QString lastError();

signals:

public slots:
    bool stopProgram();
    bool pauseProgram();
    bool startProgram();

private:
    QString m_lastError;
    QString m_currentProgramCode;
    QList<Model::ProgramModel> m_modulesLoaded;

    QScriptEngine m_engine;
};

} /* Namespace DTF */

#endif // SCRIPT_HPP
