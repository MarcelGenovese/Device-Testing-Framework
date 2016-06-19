#ifndef DTF_BACKEND_HPP
#define DTF_BACKEND_HPP

#include <QObject>
#include <QStateMachine>
#include <QTimer>
#include <QWebSocket>
#include "Request/Request.hpp"
#include "Request/LogoutRequest.hpp"
#include "Model/HostModel.hpp"
#include "Model/SessionModel.hpp"
#include "Model/AccountModel.hpp"
#include "Model/ProgramModel.hpp"
#include "Model/InterfaceSignalModel.hpp"

#define REQUEST_WATCHDOG     1
#define CONNECTION_TIMEOUT   5

namespace DTF {

class Backend : public QObject
{
    Q_OBJECT
public:
    explicit Backend(QObject *parent = 0);

    QState *stateOnline();
    QState *stateOffline();
    QState *stateSessionValid();
    QState *stateSessionInvalid();
    QState *stateDisconnected();
    QState *stateConnecting();
    QStateMachine *state();
    QStateMachine *stateProgram();

    QWebSocket *socket();

    QState *stateQueue();
    QState *stateIdle();
    QState *stateRequest();

    QState *stateProgramLoaded();
    QState *stateProgramUnloaded();
    QState *stateProgramStarted();
    QState *stateProgramStopped();
    QState *stateProgramPaused();

    void request(Request::Request* req);

    Model::HostModel *currentHost();
    void setCurrentHost(const Model::HostModel &currentHost);

    Model::SessionModel &session();

    void requestProcessRequest(Request::Request request);
    void requestProgramStart(Request::Request request);
    void requestProgramStop(Request::Request request);
    void requestProgramPause(Request::Request request);
    void requestProgramLoad(Request::Request request);
    void requestProgramUnload(Request::Request request);

    Model::ProgramModel program() const;
    void setProgram(const Model::ProgramModel &program);

signals:

    void interfaceSignal(Model::InterfaceSignalModel model);

    void sessionChanged();
    void sessionValid();
    void sessionInvalid();
    void queueFinish();
    void queueProcess();
    void requestProcess();
    void requestFinish();
    void connecting();
    void disconnected(QString reason);
    void queueNotEmpty();
    void requestCompleted(Request::Request request);
    void requestSend(Request::Request* request);
    void socketError(QString error);

    void requestLogout(Request::LogoutRequest request);

    void programLoaded();
    void programUnloaded();
    void programPaused();
    void programStopped();
    void programStarted();

public slots:
    void            disconnect();
    void setSessionInvalid();
    void sessionLogout();

private slots:
    void            connect();
    void            requestWatchdog();
    void            processQueue();
    void            onBinaryMessageReceived(QByteArray message);
    void socketTimeout();

private:
    QStateMachine m_state;
    QStateMachine m_stateProgram;

    QState m_stateOnline;
    QState m_stateOffline;

    QState m_stateSessionValid;
    QState m_stateSessionInvalid;

    QState m_stateDisconnected;
    QState m_stateConnecting;

    QState m_stateQueue;
    QState m_stateIdle;
    QState m_stateRequest;

    QState m_stateProgramLoaded;
    QState m_stateProgramUnloaded;
    QState m_stateProgramStarted;
    QState m_stateProgramStopped;
    QState m_stateProgramPaused;

    QWebSocket      m_socket;
    QTimer          m_connectTimeout;
    QTimer          m_requestWatchdog;

    QList<Request::Request*>         m_queue_idle;
    QMap<quint32, Request::Request*> m_queue_wait;

    Model::HostModel m_currentHost;
    Model::SessionModel m_session;

    Model::ProgramModel m_program;

#ifdef QT_DEBUG
    void showState() {
        qDebug() <<     "----------------------";
        if(state()->configuration().contains(stateOffline()))
            qDebug() << "State Offline:   TRUE";
        else
            qDebug() << "State Offline:   FALSE";

        if(state()->configuration().contains(stateOnline()))
            qDebug() << "State Online:    TRUE";
        else
            qDebug() << "State Online :   FALSE";

        if(state()->configuration().contains(stateSessionValid()))
            qDebug() << "Session Valid:   TRUE";
        else
            qDebug() << "Session Valid:   FALSE";

        if(state()->configuration().contains(stateSessionInvalid()))
            qDebug() << "Session Invalid: TRUE";
        else
            qDebug() << "Session Invalid: FALSE";

        if(state()->configuration().contains(stateRequest()))
            qDebug() << "State Request:   TRUE";
        else
            qDebug() << "State Request:   FALSE";
        if(state()->configuration().contains(stateQueue()))
            qDebug() << "State Queue:     TRUE";
        else
            qDebug() << "State Queue:     FALSE";
        if(state()->configuration().contains(stateIdle()))
            qDebug() << "State Idle:      TRUE";
        else
            qDebug() << "State Idle:      FALSE";

        qDebug() <<     "----------------------";
    }

    void showStateProgram() {
        qDebug() <<     "----------------------";
        if(stateProgram()->configuration().contains(stateProgramLoaded()))
            qDebug() << "Program Loaded:   TRUE";
        else
            qDebug() << "Program Loaded:   FALSE";

        if(stateProgram()->configuration().contains(stateProgramUnloaded()))
            qDebug() << "Program Unloaded:   TRUE";
        else
            qDebug() << "Program Unloaded:   FALSE";

        if(stateProgram()->configuration().contains(stateProgramStarted()))
            qDebug() << "Program Started:   TRUE";
        else
            qDebug() << "Program Started:   FALSE";

        if(stateProgram()->configuration().contains(stateProgramPaused()))
            qDebug() << "Program Paused:   TRUE";
        else
            qDebug() << "Program Paused:   FALSE";

        if(stateProgram()->configuration().contains(stateProgramStopped()))
            qDebug() << "Program Stopped:   TRUE";
        else
            qDebug() << "Program Stopped:   FALSE";

        qDebug() <<     "----------------------";
    }
#endif
};

} // namespace DTF

#endif // DTF_BACKEND_HPP
