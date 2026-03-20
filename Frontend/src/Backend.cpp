#include "Backend.hpp"
#include "Request/ScriptExceptionRequest.hpp"
#include "Form/ScriptExceptionForm.hpp"
#include "Core.hpp"
#include "Model/InterfaceModel.hpp"

namespace DTF {

Backend::Backend(QObject *parent)
    : QObject(parent),
      m_stateSessionValid(&m_stateOnline),
      m_stateSessionInvalid(&m_stateOnline),
      m_stateDisconnected(&m_stateOffline),
      m_stateConnecting(&m_stateOffline),
      m_stateQueue(&m_stateSessionValid),
      m_stateIdle(&m_stateSessionValid),
      m_stateRequest(&m_stateSessionValid),
      m_stateProgramStarted(&m_stateProgramLoaded),
      m_stateProgramStopped(&m_stateProgramLoaded),
      m_stateProgramPaused(&m_stateProgramLoaded)
{
    state()->addState(stateOffline());
    state()->addState(stateOnline());

    stateProgramLoaded()->setInitialState(stateProgramStopped());
    stateProgram()->addState(stateProgramLoaded());
    stateProgram()->addState(stateProgramUnloaded());
    stateProgram()->setInitialState(stateProgramUnloaded());

    stateSessionValid()->setInitialState(stateIdle());    
    stateOnline()->setInitialState(stateSessionInvalid());
    stateOffline()->setInitialState(stateDisconnected());
    state()->setInitialState(stateOffline());

    // Set transitions
    stateOffline()->addTransition(socket(), &QWebSocket::connected,
                                  stateOnline());

    stateOnline()->addTransition(socket(), &QWebSocket::disconnected,
                                 stateOffline());

    stateConnecting()->addTransition(socket(), &QWebSocket::disconnected,
                                 stateDisconnected());

    stateConnecting()->addTransition(this, &Backend::disconnected,
                                 stateDisconnected());

    stateOnline()->addTransition(this, &Backend::disconnected,
                                 stateOffline());

    stateDisconnected()->addTransition(this, &Backend::connecting,
                                       stateConnecting());

    stateIdle()->addTransition(this, &Backend::queueProcess,
                               stateQueue());

    stateIdle()->addTransition(this, &Backend::requestProcess,
                               stateRequest());

    stateRequest()->addTransition(this, &Backend::requestFinish,
                                  stateIdle());

    stateQueue()->addTransition(this, &Backend::queueFinish,
                                stateIdle());

    stateSessionValid()->addTransition(this, &Backend::sessionInvalid,
                                       stateSessionInvalid());

    stateSessionInvalid()->addTransition(this, &Backend::sessionValid,
                                         stateSessionValid());

    stateSessionValid()->addTransition(stateOnline(), &QState::exited,
                                       stateSessionInvalid());

    stateProgramUnloaded()->addTransition(this, &Backend::programLoaded,
                                           stateProgramLoaded());

    stateProgramLoaded()->addTransition(this, &Backend::programUnloaded,
                                         stateProgramUnloaded());

    stateProgramStarted()->addTransition(this, &Backend::programStopped,
                                         stateProgramStopped());

    stateProgramStarted()->addTransition(this, &Backend::programPaused,
                                         stateProgramPaused());

    stateProgramPaused()->addTransition(this, &Backend::programStarted,
                                         stateProgramStarted());

    stateProgramPaused()->addTransition(this, &Backend::programStopped,
                                         stateProgramStopped());

    stateProgramStopped()->addTransition(this, &Backend::programStarted,
                                         stateProgramStarted());


    // Make connections
    QObject::connect(&m_connectTimeout, &QTimer::timeout,
                     this, &Backend::socketTimeout);

    QObject::connect(stateConnecting(), &QState::exited,
                     &m_connectTimeout, &QTimer::stop);

    QObject::connect(stateOffline(), &QState::exited,
                     &m_connectTimeout, &QTimer::stop);

    QObject::connect(&m_requestWatchdog, &QTimer::timeout,
                     this, &Backend::requestWatchdog);

    QObject::connect(stateOnline(), &QState::entered,
                     this, &Backend::processQueue);

    QObject::connect(this, &Backend::queueNotEmpty,
                     this, &Backend::processQueue);

    QObject::connect(socket(), &QWebSocket::binaryMessageReceived,
                     this, &Backend::onBinaryMessageReceived);

    QObject::connect(stateDisconnected(), &QState::entered,
                     this, &Backend::disconnect);

    QObject::connect(stateOnline(), &QState::exited,
                     this, &Backend::setSessionInvalid);

    QObject::connect(this, &Backend::requestCompleted,
            this, &Backend::requestProcessRequest);


    // Start Request watchdog
    m_requestWatchdog.start(REQUEST_WATCHDOG*1000);

    // Start state machine
    state()->start();
    stateProgram()->start();
}

void Backend::requestWatchdog()
{
    Request::Request* request;

    foreach(request, m_queue_idle) {
        if(request->timedout()) {
#ifdef QT_DEBUG
            qDebug() << "Request with id " <<
                        request->id() << " and type " <<
                        request->type() << " timedout in idle state";
#endif
            request->setLastError("Request queue timeout");
            emit requestCompleted(*request);
            m_queue_idle.removeAll(request);
            delete request;
        }
    }

    foreach(request, m_queue_wait) {
        if(request->timedout()) {
#ifdef QT_DEBUG
            qDebug() << "Request with id " <<
                        request->id() << " and type " <<
                        request->type() << " timedout in wait state";
#endif
            request->setLastError("Request wait timeout");
            emit requestCompleted(*request);
            m_queue_wait.remove(request->id());
            delete request;
        }
    }
}

void Backend::request(Request::Request *req)
{
    req->setSessionToken(this->session().token());
    m_queue_idle << req;
    emit queueNotEmpty();
}


void Backend::processQueue()
{

    if(!state()->configuration().contains(stateOnline()))
        return;

    if(m_queue_idle.empty())
        return;

    emit queueProcess();

    Request::Request *request = m_queue_idle.first();

    m_queue_wait[request->id()] =  request;
    m_queue_idle.removeAll(request);

    socket()->sendBinaryMessage(request->data());

    emit queueFinish();
    emit requestSend(request);
    emit processQueue();
}

QState *Backend::stateOnline()
{
    return &m_stateOnline;
}

QState *Backend::stateOffline()
{
    return &m_stateOffline;
}

QState *Backend::stateSessionValid()
{
    return &m_stateSessionValid;
}

QState *Backend::stateSessionInvalid()
{
    return &m_stateSessionInvalid;
}

QState *Backend::stateDisconnected()
{
    return &m_stateDisconnected;
}

QState *Backend::stateConnecting()
{
    return &m_stateConnecting;
}

QStateMachine *Backend::state()
{
    return &m_state;
}

QStateMachine *Backend::stateProgram()
{
    return &m_stateProgram;
}

QWebSocket *Backend::socket()
{
    return &m_socket;
}

QState *Backend::stateQueue()
{
    return &m_stateQueue;
}

QState *Backend::stateIdle()
{
    return &m_stateIdle;
}

QState *Backend::stateRequest()
{
    return &m_stateRequest;
}

QState *Backend::stateProgramLoaded()
{
    return &m_stateProgramLoaded;
}

QState *Backend::stateProgramUnloaded()
{
    return &m_stateProgramUnloaded;
}

QState *Backend::stateProgramStarted()
{
    return &m_stateProgramStarted;
}

QState *Backend::stateProgramStopped()
{
    return &m_stateProgramStopped;
}

QState *Backend::stateProgramPaused()
{
    return &m_stateProgramPaused;
}

void Backend::disconnect()
{
    QString error = socket()->errorString();
    socket()->close();
    qDeleteAll(m_queue_idle);
    qDeleteAll(m_queue_wait);
    m_queue_idle.clear();
    m_queue_wait.clear();
    emit disconnected(error);

    if(!error.isEmpty())
        emit socketError(error);
}

void Backend::connect()
{
    if(currentHost()->host().isEmpty()) return;
    emit connecting();

    m_connectTimeout.start(CONNECTION_TIMEOUT*1000);

    QUrl url("ws://" + currentHost()->host() +
             ":" + QString::number(currentHost()->port()));
#ifdef QT_DEBUG
    qDebug() << "Connecting to " << url;
#endif
    socket()->open(url);
}

void Backend::onBinaryMessageReceived(QByteArray message)
{
    emit requestProcess();
    Request::Request request(message);
    Model::InterfaceSignalModel signal;

    // THIS IS A REQUEST FROM SERVER TO CLIENTS
    if(request.id() == 0) {
        switch(request.type()) {
            case Request::Request::getRequestType("InterfaceSignalRequest"):
                #ifdef QT_DEBUG
                qDebug() << "Interface signal request received.";
                #endif
                signal = request.getModel<Model::InterfaceSignalModel>();

                emit interfaceSignal(signal);
                // Inject into qml here ....
            break;

            case Request::Request::getRequestType("SessionTransformedRequest"):
                m_session = request.getModel<Model::SessionModel>();
                #ifdef QT_DEBUG
                qDebug() << "Session transformed to master with token " +
                            m_session.token() + " and master " + m_session.isMaster();
                #endif
                emit sessionChanged();
            break;

            case Request::Request::getRequestType("SessionCreatedRequest"):
                m_session = request.getModel<Model::SessionModel>();
                #ifdef QT_DEBUG
                qDebug() << "Session stored with token " +
                            m_session.token() + " and account " +
                            m_session.account().username() + " is master: " +
                            m_session.isMaster();
                #endif
                emit sessionValid();
            break;

            case Request::Request::getRequestType("RenderInterfaceRequest"):
                Model::InterfaceModel iface = request.getModel<Model::InterfaceModel>();
                CORE->frmMain()->setInterface(iface);
                #ifdef QT_DEBUG
                qDebug() << "Interface requested: " + iface.title();
                #endif
            break;
        }

        emit requestCompleted(request);

        return;
    }

    // THIS IS A RESPONSE FROM BACKEND TO AN EXISTING REQUEST
    if(m_queue_wait.find(request.id()) != m_queue_wait.end()) {
        delete m_queue_wait[request.id()];
        m_queue_wait.remove(request.id());
        emit requestCompleted(request);
        emit requestFinish();

        switch(request.type()) {
            case Request::Request::getRequestType("LogoutRequest"):
            setSessionInvalid();
            break;
        }

        return;
    }

#ifdef QT_DEBUG
    qDebug() << "Invalid request data received.";
#endif
    emit requestFinish();
}

void Backend::socketTimeout()
{
    disconnect();
    emit socketError(tr("Socket timeout"));
}

Model::ProgramModel Backend::program() const
{
    return m_program;
}

void Backend::setProgram(const Model::ProgramModel &program)
{
    m_program = program;
}

void Backend::setSessionInvalid()
{
    m_session = Model::SessionModel();
    emit sessionInvalid();
}

void Backend::sessionLogout()
{
    Request::LogoutRequest *request = new Request::LogoutRequest();
    this->request(request);
}

Model::SessionModel &Backend::session()
{
    return m_session;
}

Model::HostModel *Backend::currentHost()
{
    return &m_currentHost;
}

void Backend::setCurrentHost(const Model::HostModel &currentHost)
{
    m_currentHost = currentHost;
}

void Backend::requestProcessRequest(Request::Request request)
{
    switch(request.type()) {
        case Request::Request::getRequestType("ProgramStartRequest"):
            requestProgramStart(request);
        break;

        case Request::Request::getRequestType("ProgramStopRequest"):
            requestProgramStop(request);
        break;

        case Request::Request::getRequestType("ProgramPauseRequest"):
            requestProgramPause(request);
        break;

        case Request::Request::getRequestType("ProgramLoadRequest"):
            requestProgramLoad(request);
        break;

        case Request::Request::getRequestType("ProgramUnloadRequest"):
            requestProgramUnload(request);
        break;

        case Request::Request::getRequestType("ScriptExceptionRequest"):
            Model::UncaughtExceptionModel model = request.getModel<Model::UncaughtExceptionModel>();
            Form::ScriptExceptionForm *form = new Form::ScriptExceptionForm(model);
            form->show();
        break;
    }
}

void Backend::requestProgramStart(Request::Request request)
{
    if(request.success()) {
        emit programStarted();
    }
}

void Backend::requestProgramStop(Request::Request request)
{
    if(request.success()) {
        emit programStopped();
    }
}

void Backend::requestProgramPause(Request::Request request)
{
    if(request.success()) {
        emit programPaused();
    }
}

void Backend::requestProgramLoad(Request::Request request)
{
    if(request.success()) {
        Model::ProgramModel program = request.getModel<Model::ProgramModel>();
        setProgram(program);

        emit programLoaded();
    }
}

void Backend::requestProgramUnload(Request::Request request)
{
    if(request.success()) {
        emit programUnloaded();
    }
}

} // namespace DTF

