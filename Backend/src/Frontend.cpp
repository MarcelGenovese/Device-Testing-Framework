#include "Frontend.hpp"
#include "Core.hpp"
#include "ConfigChild.hpp"
#include "Request/AccountsRequest.hpp"
#include "Request/LoginRequest.hpp"
#include "Request/SessionCreatedRequest.hpp"
#include "Request/SessionTransformedRequest.hpp"
#include "Request/SessionGainMasterRequest.hpp"
#include <QTimer>
#include "Request/LogoutRequest.hpp"
#include "Request/RenderInterfaceRequest.hpp"
#include "Model/LogModel.hpp"
#include "Model/FilterModel.hpp"
#include "Script.hpp"

#include "Request/ProgramLoadRequest.hpp"
#include "Request/ProgramUnloadRequest.hpp"
#include "Request/ProgramStartRequest.hpp"
#include "Request/ProgramStopRequest.hpp"
#include "Request/ProgramPauseRequest.hpp"
#include "Request/ScriptExceptionRequest.hpp"
#include "Request/InterfaceSignalRequest.hpp"

namespace DTF {



Frontend::Frontend(QObject *parent)
    : QObject(parent),
      m_stateProgramStarted(&m_stateProgramLoaded),
      m_stateProgramStopped(&m_stateProgramLoaded),
      m_stateProgramPaused(&m_stateProgramLoaded)
{
    stateProgramLoaded()->setInitialState(stateProgramStopped());
    stateProgram()->addState(stateProgramLoaded());
    stateProgram()->addState(stateProgramUnloaded());
    stateProgram()->setInitialState(stateProgramUnloaded());

    QTimer::singleShot(0, this, &Frontend::initStateMachine);
}

QStateMachine *Frontend::stateProgram()
{
    return &m_stateProgram;
}


QState *Frontend::stateProgramLoaded()
{
    return &m_stateProgramLoaded;
}

QState *Frontend::stateProgramUnloaded()
{
    return &m_stateProgramUnloaded;
}

QState *Frontend::stateProgramStarted()
{
    return &m_stateProgramStarted;
}

QState *Frontend::stateProgramStopped()
{
    return &m_stateProgramStopped;
}

QState *Frontend::stateProgramPaused()
{
    return &m_stateProgramPaused;
}

QList<QWebSocket *> &Frontend::clients()
{
    return m_clients;
}



Frontend::~Frontend()
{

    if(m_server) {
        QWebSocket *client;
        foreach(client, m_clients) {
            client->close(QWebSocketProtocol::CloseCodeGoingAway,
                          "Server shutdown.");
        }

        m_server->close();
        //delete m_server; // Must not be deleted cause
                           // its a child of this qobject
    }

    qDeleteAll(m_clients.begin(), m_clients.end());
}



bool Frontend::load(ConfigChild config)
{
    QString iface = config["iface"].value().toString();
    quint16 port = config["port"].value().toUInt();

    CORE->log().log("[IFACE] Loading frontend server");

    m_server = new QWebSocketServer("Device Testing Framework",
                                    QWebSocketServer::NonSecureMode, this);
    bool retVal = m_server->listen(QHostAddress(iface), port);
    CORE->log().info("Listening on " + iface + ":" + QString::number(port));

    if(!retVal) {
        CORE->log().error("[IFACE] Error listening on " +
                               iface + ":" +
                               QString::number(port));

        CORE->log().fatal(m_server->errorString());

        return false;
    }

    m_ping.setInterval(config["ping"].value().toUInt()*1000);
    connect(m_server, &QWebSocketServer::newConnection,
            this, &Frontend::onNewConnection);
    connect(&m_ping, &QTimer::timeout,
            this, &Frontend::ping);

    connect(&CORE->script(), &Script::scriptPrint,
            this, &Frontend::scriptPrintToLog);

    m_ping.start();

    return true;
}



void Frontend::onNewConnection()
{
    QWebSocket *pSocket = m_server->nextPendingConnection();

    connect(pSocket, &QWebSocket::textMessageReceived, this, &Frontend::processTextMessage);
    connect(pSocket, &QWebSocket::binaryMessageReceived, this, &Frontend::processBinaryMessage);
    connect(pSocket, &QWebSocket::disconnected, this, &Frontend::socketDisconnected);
    connect(pSocket, &QWebSocket::pong, this, &Frontend::pong);

    CORE->log().log("[IFACE] New Frontend connection [" + pSocket->peerAddress().toString() + "]");

    m_clients << pSocket;
}



void Frontend::processTextMessage(QString message)
{
    Q_UNUSED(message);
#ifdef QT_DEBUG
    CORE->log().debug("[IFACE] Frontend processTextMessage() not implemented yet");
#endif
}



void Frontend::response(Request::Request &request, QWebSocket *client)
{
    client->sendBinaryMessage(request.data());
}

void Frontend::responseAll(Request::Request &req)
{
    Request::Request request = req;
    request.setId(0);

    foreach(auto client, CORE->frontend().clients()) {
        if(client->property("session").isValid()) {
            Model::SessionModel session = client->property("session").value<Model::SessionModel>();
            if(session.isValid())
                response(request, client);
        }
    }
}

void Frontend::requestIfaceSignal(Request::Request &request, QWebSocket *client)
{
    Model::SessionModel session =
            client->property("session").value<Model::SessionModel>();

    if(session.isSlave())
        return;


    Model::InterfaceSignalModel model =
            request.getModel<Model::InterfaceSignalModel>();

    Request::InterfaceSignalRequest req(model);
    req.setSuccess();
    foreach(auto target, m_clients) {
        if(target != client) {
            target->sendBinaryMessage(req.data());
        }
    }

    request.setSuccess();

    addModelToSignalCache(model);
    addModelToSignalUnhandledCache(model);
}

void Frontend::requestModules(Request::Request &request, QWebSocket *client)
{
    Q_UNUSED(client)
    auto modules = CORE->data().findAllModules();

    if(CORE->data().lastError().isEmpty()) {
        request.setModels(modules);
        request.setSuccess();
    } else {
        request.setLastError(CORE->data().lastError());
    }
}

void Frontend::requestPrograms(Request::Request &request, QWebSocket *client)
{
    Q_UNUSED(client)
    auto programs = CORE->data().findAllPrograms();

    if(CORE->data().lastError().isEmpty()) {
        request.setModels(programs);
        request.setSuccess();
    } else {
        request.setLastError(CORE->data().lastError());
    }
}

void Frontend::requestRoles(Request::Request &request)
{
    auto roles = CORE->data().findAllRoles();

    if(!roles.isEmpty()) {
        request.setModels(roles);
        request.setSuccess();
    } else {
        request.setLastError(tr("Empty resultset"));
    }
}

void Frontend::requestAccounts(Request::Request &request)
{
    auto accounts = CORE->data().findAllAccounts();

    if(!accounts.isEmpty()) {
        request.setModels(accounts);
        request.setSuccess();
    } else {
        request.setLastError(tr("Empty resultset"));
    }
}

void Frontend::requestLogin(Request::Request &request, QWebSocket *client)
{
    auto account = request.getModel<Model::AccountModel>();

    QString username = account.username();
    QString hash     = account.password();

    account = CORE->data().findAccountByUsername(username);
    if(account.isEmpty()) {
        request.setLastError(tr("Account not found"));
        CORE->log().info(QString("[IFACE] Account not found " + username + " [") + client->peerAddress().toString() + "]");
        return;
    }

    if(!account.hashMatchPassword(hash)) {
        CORE->log().info(QString("[IFACE] Login invalid for " + username + " [") + client->peerAddress().toString() + "]");
        request.setLastError(tr("Login invalid"));
        return;
    }

    // LOGIN OK CREATE SESSION HERE
    Model::SessionModel session;
    CORE->data().updateAccountLastLogin(account);
    QMap<QString, QVariant> params;
    params["account"].setValue(account);

    if(CORE->data().findValidMasterSession().isMaster()) {
        session = CORE->data().createSession(account);
        CORE->log().info(QString("[IFACE] Slave login [") + client->peerAddress().toString() + "]", &params);
    } else {
        session = CORE->data().createMasterSession(account);
        CORE->log().info(QString("[IFACE] Master login [") + client->peerAddress().toString() + "]", &params);
    }

    QVariant sessionProperty;
    sessionProperty.setValue(session);
    client->setProperty("session", sessionProperty);

    // Send session to frontend here ....
    Request::SessionCreatedRequest response(session);
    this->response(response, client);

    // Send program status to frontend here!
    sendProgramStatus(client);

    // Send GUI to frontend here
    sendInterfaceClient(client);

    // Send interface cache to client
    foreach(auto signal, m_ifaceSignalCache) {
        Request::InterfaceSignalRequest req(signal);
        client->sendBinaryMessage(req.data());
    }

    request.setSuccess();
}

void Frontend::requestLogout(Request::Request &request, QWebSocket *client)
{
    Model::SessionModel session =
            client->property("session").value<Model::SessionModel>();

    QVariant sessionObj;
    client->setProperty("session", sessionObj);

    QString username = session.account().username();
    if(CORE->data().deleteSessionByToken(session.token())) {
        QMap<QString, QVariant> params;
        params["account"].setValue(session.account());
        CORE->log().info(QString("[IFACE] Logout ") + " [" + client->peerAddress().toString() + "]", &params);

        request.setSuccess();

        if(!CORE->data().findValidMasterSession().isMaster()) {
            // There is no valid master session anymore. Lets take a look if
            // there is a slave session we can transform into a master session.
            Model::SessionModel slaveSession = CORE->data().findValidSlaveSession();
            if(slaveSession.isSlave()) {
                bool result = CORE->data().slaveSessionToMaster(slaveSession.token());

                if(result) {
                    slaveSession = CORE->data().findValidMasterSession();
                    if(slaveSession.isMaster()) {
                        // Send to frontend that the session has been transformed
                        slaveSession.setTransformUsername(session.account().username());
                        Request::SessionTransformedRequest response(slaveSession);
                        QVariant sessionObj;
                        sessionObj.setValue(slaveSession);
                        // Send response to session client
                        foreach(auto sessionClient, m_clients) {
                            QVariant sessionPrototype = sessionClient->property("session");
                            Model::SessionModel clientSession = sessionPrototype.value<Model::SessionModel>();

                            if(slaveSession.token() == clientSession.token()) {
                                sessionClient->setProperty("session", sessionObj);
                                this->response(response, sessionClient);
                                break;
                            }
                        }
                    }
                }
            }
        }
    }
}

void Frontend::requestAccountSave(Request::Request &request, QWebSocket *client)
{
    Q_UNUSED(client)

    QMap<QString, QVariant> params;
    params["account"].setValue(getAccountByClient(client));

    auto account = request.getModel<Model::AccountModel>();

    if(!CORE->data().saveAccount(account)) {
        if(account.lastError().length())
            request.setLastError(account.lastError());
        else
            account.setLastError(CORE->data().lastError());

        CORE->log().info("[USER] Cannot save account " + account.username() +  "(" + account.lastError() + request.lastError() + ")", &params);

        return;
    }

    CORE->log().info("[USER] Account saved " + account.username(), &params);

    request.setSuccess();
}

void Frontend::requestAccountAdd(Request::Request &request, QWebSocket *client)
{
    QMap<QString, QVariant> params;
    params["account"].setValue(getAccountByClient(client));

    auto account = request.getModel<Model::AccountModel>();

    if(!CORE->data().addAccount(account)) {
        if(account.lastError().length())
            request.setLastError(account.lastError());
        else
            account.setLastError(CORE->data().lastError());

        CORE->log().error("[USER] Cannot create account " + account.username() +  "(" + account.lastError() + request.lastError() + ")", &params);

        return;
    }

    CORE->log().info("[USER] Account created " + account.username(), &params);

    request.setSuccess();
}

void Frontend::requestAccountDelete(Request::Request &request, QWebSocket *client)
{
    QMap<QString, QVariant> params;
    params["account"].setValue(getAccountByClient(client));

    auto account = request.getModel<Model::AccountModel>();
    QString accountName = account.username();
    if(!CORE->data().deleteAccount(account)) {
        if(account.lastError().length())
            request.setLastError(account.lastError());
        else
            account.setLastError(CORE->data().lastError());

        CORE->log().error("[USER] Cannot delete account " + accountName +  "(" + account.lastError() + request.lastError() + ")", &params);
        return;
    }

    CORE->log().info("[USER] Account deleted " + accountName, &params);
    request.setSuccess();
}

void Frontend::requestProgramSave(Request::Request &request, QWebSocket *client)
{
    QMap<QString, QVariant> params;
    params["account"].setValue(getAccountByClient(client));

    auto program = request.getModel<Model::ProgramModel>();

    if(!CORE->data().saveProgram(program)) {
        if(program.lastError().length())
            request.setLastError(program.lastError());
        else
            program.setLastError(CORE->data().lastError());

        CORE->log().error("[USER] Cannot save program code " + program.name() + QString(" (") + request.lastError() + ")", &params);
        return;
    }

    CORE->log().info("[USER] Program saved " + program.name(), &params);
    request.setSuccess();
}

void Frontend::requestProgramAdd(Request::Request &request, Model::SessionModel &session, QWebSocket *client)
{
    QMap<QString, QVariant> params;
    params["account"].setValue(getAccountByClient(client));

    auto program = request.getModel<Model::ProgramModel>();
    program.setAccount(session.account());

    if(!CORE->data().addProgram(program)) {
        if(program.lastError().length())
            request.setLastError(program.lastError());
        else
            program.setLastError(CORE->data().lastError());

        CORE->log().error("[USER] Cannot create program " + program.name() +  "(" + request.lastError() + program.lastError() + ")", &params);
        return;
    }

    CORE->log().info("[USER] Program saved " + program.name(), &params);
    request.setSuccess();
}

void Frontend::requestProgramDelete(Request::Request &request, QWebSocket *client)
{
    QMap<QString, QVariant> params;
    params["account"].setValue(getAccountByClient(client));

    auto program = request.getModel<Model::ProgramModel>();

    QString programName = program.name();
    if(!CORE->data().deleteProgram(program)) {
        if(program.lastError().length())
            request.setLastError(program.lastError());
        else
            program.setLastError(CORE->data().lastError());

        CORE->log().error("[USER] Cannot delete program " + programName +  "(" + request.lastError() + program.lastError() + ")", &params);
        return;
    }

    CORE->log().info("[USER] Program deleted " + programName, &params);
    request.setSuccess();
}

void Frontend::requestLogs(Request::Request &request, QWebSocket *client)
{
    QList<Model::LogModel> logs;
    Model::FilterModel filter = request.getModel<Model::FilterModel>();

    logs = CORE->data().getLogsByFilter(filter);

    if(CORE->data().lastError().length()) {
        request.setLastError(CORE->data().lastError());
    } else {
        request.setModels(logs);
        request.setSuccess();
    }
}

void Frontend::requestLogClear(Request::Request &request, QWebSocket *client)
{
    QMap<QString, QVariant> params;
    params["account"].setValue(getAccountByClient(client));

    if(!CORE->data().clearLog()) {
        request.setLastError(CORE->data().lastError());
        CORE->log().error("[USER] Cannot clear log " + QString(" (") + request.lastError() + ")", &params);
    } else {
        CORE->log().info("[USER] Log cleared ", &params);
        request.setSuccess();
    }
}

void Frontend::requestSessionGainMaster(Request::Request &request, QWebSocket *client)
{
    QMap<QString, QVariant> params;
    params["account"].setValue(getAccountByClient(client));

    QVariant sessionObj = client->property("session");
    Model::SessionModel sessionSlave = sessionObj.value<Model::SessionModel>();

    // First transform current master session into slave session
    Model::SessionModel sessionMaster = CORE->data().findValidMasterSession();
    if(sessionMaster.isMaster() && CORE->data().masterSessionToSlave(sessionMaster.token())) {
        foreach(auto sessionClient, m_clients) {
            QVariant sessionPrototype = sessionClient->property("session");
            Model::SessionModel clientSession = sessionPrototype.value<Model::SessionModel>();

            if(sessionMaster.token() == clientSession.token()) {
                // Set new session to client
                sessionMaster.setTransformUsername(sessionSlave.account().username());
                sessionMaster.setSlave();
                sessionPrototype.setValue(sessionMaster);
                sessionClient->setProperty("session", sessionPrototype);
                Request::SessionTransformedRequest response1(sessionMaster);
                this->response(response1, sessionClient);
                break;
            }
        }
    } else {
        request.setLastError("Error transforming current master to slave session");
        CORE->log().error("[USER] Cannot gain master privileges " + QString(" (") + request.lastError() + ")", &params);
        return;
    }

    // Now transform slave session into master session
    if(CORE->data().slaveSessionToMaster(sessionSlave.token())) {
        QString username = sessionMaster.account().username();
        sessionMaster = CORE->data().findValidMasterSession();
        if(sessionMaster.isMaster()) {
            sessionMaster.setTransformUsername(username);
            request.success();
            Request::SessionTransformedRequest response(sessionMaster);
            this->response(response, client);

            sessionObj.setValue(sessionMaster);
            client->setProperty("session", sessionObj);

            CORE->log().info("[USER] Session transformed into master ", &params);

            return;
        }
    }

    request.setLastError("Error transforming slave to master session");
    CORE->log().error("[USER] Cannot gain master privileges " + QString(" (") + request.lastError() + ")", &params);
}

void Frontend::requestProgramStart(Request::Request &request, QWebSocket *client)
{
    QMap<QString, QVariant> params;
    params["account"].setValue(getAccountByClient(client));

    if(CORE->script().startProgram()) {
        CORE->log().info("[USER] Program start requested " + QString(" (") + CORE->script().programModel().name() + ")", &params);
        request.setSuccess();
    } else {
        request.setLastError(CORE->script().lastError());
        CORE->log().error("[USER] Cannot start program " + CORE->script().programModel().name() + QString(" (") + request.lastError() + ")", &params);
    }
}

void Frontend::requestProgramStop(Request::Request &request, QWebSocket *client)
{
    QMap<QString, QVariant> params;
    params["account"].setValue(getAccountByClient(client));

    if(CORE->script().stopProgram()) {
        if(CORE->script().result().toString().isEmpty())
        CORE->log().info("[USER] Program stop requested " + QString(" (") + CORE->script().programModel().name() + ")", &params);
        request.setSuccess();
    } else {
        request.setLastError(CORE->script().lastError());
        CORE->log().error("[USER] Cannot stop program " + CORE->script().programModel().name() + QString(" (") + request.lastError() + ")", &params);
    }
}

void Frontend::requestProgramPause(Request::Request &request, QWebSocket *client)
{
    QMap<QString, QVariant> params;
    params["account"].setValue(getAccountByClient(client));

    if(CORE->script().pauseProgram()) {
        CORE->log().info("[USER] Program pause requested " + QString(" (") + CORE->script().programModel().name() + ")", &params);
        request.setSuccess();
    } else {
        CORE->log().error("[USER] Cannot pause program " + CORE->script().programModel().name() + QString(" (") + request.lastError() + ")", &params);
        request.setLastError(CORE->script().lastError());
    }
}

void Frontend::requestProgramLoad(Request::Request &request, QWebSocket *client)
{
    QMap<QString, QVariant> params;
    params["account"].setValue(getAccountByClient(client));

    Model::ProgramModel program = request.getModel<Model::ProgramModel>();

    if(CORE->script().loadProgram(program)) {
        program = CORE->script().programModel();
        request.setModel(program);
        request.setSuccess();
        CORE->log().info("[USER] Program load requested " + QString(" (") + program.name() + ")", &params);
    } else {
        request.setLastError(CORE->script().lastError());
        CORE->log().error("[USER] Cannot load program " + program.name() + QString(" (") + request.lastError() + ")", &params);
    }
}

void Frontend::requestProgramUnload(Request::Request &request, QWebSocket *client)
{
    QMap<QString, QVariant> params;
    params["account"].setValue(getAccountByClient(client));

    QString programName = CORE->script().programModel().name();
    if(CORE->script().unloadProgram()) {
        request.setSuccess();
        CORE->log().info("[USER] Program unload requested " + QString(" (") + programName + ")", &params);
    } else {
        request.setLastError(CORE->script().lastError());
        CORE->log().error("[USER] Cannot unload program " + programName + QString(" (") + request.lastError() + ")", &params);
    }
}

void Frontend::requestProgramCode(Request::Request &request, QWebSocket *client)
{
    QMap<QString, QVariant> params;
    params["account"].setValue(getAccountByClient(client));

    Model::ProgramModel program = request.getModel<Model::ProgramModel>();

    QString code = CORE->data().getProgramCodeById(program.id());
    program.setCode(code);
    request.setModel(program);

    if(code.length()) {
        request.setSuccess();
    } else {
        request.setLastError("Code empty.");
    }
}

void Frontend::requestProgramCodeSave(Request::Request &request, QWebSocket *client)
{
    QMap<QString, QVariant> params;
    params["account"].setValue(getAccountByClient(client));

    Model::ProgramModel program = request.getModel<Model::ProgramModel>();

    bool result = CORE->data().setProgramCodeById(program);

    if(result) {
        request.setSuccess();
        CORE->log().info("[USER] Program code saved " + program.name(), &params);
    } else {
        request.setLastError(CORE->data().lastError());
        CORE->log().error("[USER] Cannot save program code " + program.name() + QString(" (") + request.lastError() + ")", &params);
    }
}

void Frontend::requestReports(Request::Request &request, QWebSocket *client)
{
    QList<Model::ReportModel> reports;
    Model::FilterModel filter = request.getModel<Model::FilterModel>();

    reports = CORE->data().getReportsByFilter(filter);

    if(CORE->data().lastError().length()) {
        request.setLastError(CORE->data().lastError());
    } else {
        request.setModels(reports);
        request.setSuccess();
    }
}

void Frontend::requestReportDelete(Request::Request &request, QWebSocket *client)
{
    QMap<QString, QVariant> params;
    params["account"].setValue(getAccountByClient(client));

    Model::ReportModel report = request.getModel<Model::ReportModel>();

    quint32 reportId = report.id();
    bool result = CORE->data().deleteReport(report);
    if(!result) {
        request.setLastError(CORE->data().lastError());
        CORE->log().error("[USER] Cannot delete report " + reportId + QString(" (") + request.lastError() + ")", &params);
    } else {
        request.setSuccess();
        CORE->log().info("[USER] Report deleted " + reportId + QString(" (") + request.lastError() + ") " + "[" + report.title() + "]", &params);
    }
}

void Frontend::requestInterfaces(Request::Request &request, QWebSocket *client)
{
    Q_UNUSED(client)
    auto interfaces = CORE->data().findAllInterfaces();
    QString error = CORE->data().lastError();
    if(error.isEmpty()) {
        request.setModels(interfaces);
        request.setSuccess();
    } else {
        request.setLastError(error);
    }
}

void Frontend::requestInterfaceDel(Request::Request &request, QWebSocket *client)
{
    QMap<QString, QVariant> params;
    params["account"].setValue(getAccountByClient(client));

    auto iface = request.getModel<Model::InterfaceModel>();
    QString ifaceName = iface.title();
    if(!CORE->data().deleteInterface(iface)) {
        if(iface.lastError().length())
            request.setLastError(iface.lastError());
        else
            iface.setLastError(CORE->data().lastError());

        CORE->log().error("[USER] Cannot delete interface " + ifaceName +  "(" + request.lastError() + iface.lastError() + ")", &params);

        return;
    }

    CORE->log().info("[USER] Interface deleted " + ifaceName +  "(" + request.lastError() + ")", &params);
    request.setSuccess();
}

void Frontend::requestInterfaceAdd(Request::Request &request, Model::SessionModel &session, QWebSocket *client)
{
    QMap<QString, QVariant> params;
    params["account"].setValue(getAccountByClient(client));

    auto iface = request.getModel<Model::InterfaceModel>();
    iface.setAccount(session.account());

    if(!CORE->data().addInterface(iface)) {
        QString error = CORE->data().lastError();
        if(iface.lastError().length())
            request.setLastError(iface.lastError());
        else
            request.setLastError(error);

        CORE->log().error("[USER] Cannot create interface " + iface.title() +  "(" + request.lastError() + ")", &params);

        return;
    }

    CORE->log().info("[USER] Interface created " + iface.title() +  "(" + request.lastError() + ")", &params);
    request.setSuccess();
}

void Frontend::requestInterfaceSav(Request::Request &request, QWebSocket *client)
{
    QMap<QString, QVariant> params;
    params["account"].setValue(getAccountByClient(client));

    auto iface = request.getModel<Model::InterfaceModel>();

    if(!CORE->data().saveInterface(iface)) {
        QString error = CORE->data().lastError();
        if(iface.lastError().length())
            request.setLastError(iface.lastError());
        else
            request.setLastError(error);

        CORE->log().error("[USER] Cannot save interface " + iface.title() +  "(" + request.lastError() + ")", &params);

        return;
    }

    CORE->log().info("[USER] Interface saved " + iface.title(), &params);
    request.setSuccess();
}

void Frontend::requestInterfaceCode(Request::Request &request, QWebSocket *client)
{
    Model::InterfaceModel iface = request.getModel<Model::InterfaceModel>();

    QString code = CORE->data().getInterfaceCodeById(iface.id());
    iface.setCode(code);
    request.setModel(iface);

    if(code.length()) {
        request.setSuccess();
    } else {
        request.setLastError("Code empty.");
    }
}

void Frontend::requestInterfaceCodeSave(Request::Request &request, QWebSocket *client)
{
    QMap<QString, QVariant> params;
    params["account"].setValue(getAccountByClient(client));

    Model::InterfaceModel iface = request.getModel<Model::InterfaceModel>();

    bool result = CORE->data().setInterfaceCodeById(iface);

    if(result) {
        request.setSuccess();
        CORE->log().info("[USER] Interface code saved " + iface.title(), &params);
    } else {
        request.setLastError(CORE->data().lastError());
        CORE->log().error("[USER] Cannot save interface code " + iface.title() +  "(" + request.lastError() + ")", &params);
    }
}

void Frontend::requestTemplates(Request::Request &request, QWebSocket *client)
{
    Q_UNUSED(client)
    auto tpls = CORE->data().findAllTemplates();
    QString error = CORE->data().lastError();
    if(error.isEmpty()) {
        request.setModels(tpls);
        request.setSuccess();
    } else {
        request.setLastError(error);
    }
}

void Frontend::requestTemplateDel(Request::Request &request, QWebSocket *client)
{
    QMap<QString, QVariant> params;
    params["account"].setValue(getAccountByClient(client));

    auto tpl = request.getModel<Model::TemplateModel>();
    QString tplName = tpl.name();
    if(!CORE->data().deleteTemplate(tpl)) {
        if(tpl.lastError().length())
            request.setLastError(tpl.lastError());
        else
            tpl.setLastError(CORE->data().lastError());

        CORE->log().error("[USER] Cannot delete template " + tplName +  "(" + request.lastError() + tpl.lastError() + ")", &params);

        return;
    }

    CORE->log().info("[USER] Template deleted " + tplName, &params);
    request.setSuccess();
}

void Frontend::requestTemplateAdd(Request::Request &request, Model::SessionModel &session, QWebSocket* client)
{
    QMap<QString, QVariant> params;
    params["account"].setValue(getAccountByClient(client));

    auto tpl = request.getModel<Model::TemplateModel>();
    tpl.setAccount(session.account());

    if(!CORE->data().addTemplate(tpl)) {
        QString error = CORE->data().lastError();
        if(tpl.lastError().length())
            request.setLastError(tpl.lastError());
        else
            request.setLastError(error);

        CORE->log().error("[USER] Cannot create template " + tpl.name() +  "(" + request.lastError() + tpl.lastError() + ")", &params);

        return;
    }

    CORE->log().info("[USER] Template created " + tpl.name(), &params);
    request.setSuccess();
}

void Frontend::requestTemplateSav(Request::Request &request, QWebSocket *client)
{
    QMap<QString, QVariant> params;
    params["account"].setValue(getAccountByClient(client));

    auto tpl = request.getModel<Model::TemplateModel>();

    if(!CORE->data().saveTemplate(tpl)) {
        QString error = CORE->data().lastError();
        if(tpl.lastError().length())
            request.setLastError(tpl.lastError());
        else
            request.setLastError(error);

        CORE->log().error("[USER] Cannot save template " + tpl.name() +  "(" + request.lastError() + tpl.lastError() + ")", &params);

        return;
    }

    CORE->log().info("[USER] Template saved " + tpl.name(), &params);
    request.setSuccess();
}

void Frontend::requestTemplateCode(Request::Request &request, QWebSocket *client)
{
    Model::TemplateModel tpl = request.getModel<Model::TemplateModel>();

    QString code = CORE->data().getTemplateCodeById(tpl.id());
    tpl.setCode(code);
    request.setModel(tpl);

    if(code.length()) {
        request.setSuccess();
    } else {
        request.setLastError("Code empty.");
    }
}

void Frontend::requestTemplateCodeSave(Request::Request &request, QWebSocket *client)
{
    QMap<QString, QVariant> params;
    params["account"].setValue(getAccountByClient(client));

    Model::TemplateModel tpl = request.getModel<Model::TemplateModel>();

    bool result = CORE->data().setTemplateCodeById(tpl);

    if(result) {
        request.setSuccess();
        CORE->log().info("[USER] Template code saved" + tpl.name(), &params);
    } else {
        request.setLastError(CORE->data().lastError());
        CORE->log().error("[USER] Cannot save template code " + tpl.name() +  "(" + request.lastError() + ")", &params);
    }
}

void Frontend::sendProgramStatus(QWebSocket *client)
{
    auto state = stateProgram();

    if(state->configuration().contains(stateProgramLoaded())) {
        Request::ProgramLoadRequest request(CORE->script().programModel());
        request.setSuccess();
        this->response(request, client);

        if(state->configuration().contains(stateProgramPaused())) {
            Request::ProgramPauseRequest request;
            request.setSuccess();
            this->response(request, client);
        }

        if(state->configuration().contains(stateProgramStarted())) {
            Request::ProgramStartRequest request;
            request.setSuccess();
            this->response(request, client);
        }

        if(state->configuration().contains(stateProgramStopped())) {
            Request::ProgramStopRequest request;
            auto result = CORE->script().result();
            request.setLastError(result.toString());
            request.setSuccess();
            this->response(request, client);
        }
    }

    if(state->configuration().contains(stateProgramUnloaded())) {
        Request::ProgramUnloadRequest request;
        request.setSuccess();
        this->response(request, client);
    }
}

void Frontend::sendProgramStatusAll()
{
    foreach(auto client, CORE->frontend().clients()) {
        sendProgramStatus(client);
    }
}

void Frontend::sendInterface()
{
    m_ifaceSignalCache.clear();
    m_ifaceSignalUnhandled.clear();

    Request::RenderInterfaceRequest request(CORE->script().currentIface());
    if(CORE->script().currentIface().id())
        request.setSuccess();

    this->responseAll(request);
}

void Frontend::sendInterfaceClient(QWebSocket* client)
{
    Request::RenderInterfaceRequest request(CORE->script().currentIface());
    if(CORE->script().currentIface().id())
        request.setSuccess();

    client->sendBinaryMessage(request.data());
}

void Frontend::updateInterface()
{
    QMutexLocker lock(CORE->script().signalMutex());

    QList<Request::InterfaceSignalRequest>& requests =
            CORE->script().currentRequests();

    foreach(auto request, requests) {
        this->responseAll(request);
        Model::InterfaceSignalModel model =
                request.getModel<Model::InterfaceSignalModel>();
        addModelToSignalCache(model);
    }

    CORE->script().currentRequests().clear();
}

void Frontend::sendLog(Request::DebugLogRequest &request)
{
    this->responseAll(request);
}

void Frontend::scriptPrintToLog(QString text)
{
    CORE->log().info("[SCRIPT] " + text);
}

void Frontend::programException()
{
    Model::UncaughtExceptionModel model;
    model.setText(CORE->script().engine()->uncaughtException().toString());
    model.setLine(CORE->script().engine()->uncaughtExceptionLineNumber());
    model.setBacktrace(CORE->script().engine()->uncaughtExceptionBacktrace());
    model.setProgram(CORE->script().programModel());
    Request::ScriptExceptionRequest request(model);

    CORE->log().error("[USER] Program exception " + model.program().name() + ":" + QString::number(model.line()) + " (" + model.text() + ")");
    responseAll(request);
}

void Frontend::disconnectQueue()
{

}

void Frontend::initStateMachine()
{
    QObject::connect(&CORE->script(), &Script::programException,
                     this, &Frontend::programException);

    stateProgramUnloaded()->addTransition(&CORE->script(), &Script::programLoaded,
                                           stateProgramLoaded());

    stateProgramLoaded()->addTransition(&CORE->script(), &Script::programUnloaded,
                                         stateProgramUnloaded());

    stateProgramStarted()->addTransition(&CORE->script(), &Script::programStopped,
                                         stateProgramStopped());

    stateProgramStarted()->addTransition(&CORE->script(), &Script::programPaused,
                                         stateProgramPaused());

    stateProgramPaused()->addTransition(&CORE->script(), &Script::programStarted,
                                         stateProgramStarted());

    stateProgramPaused()->addTransition(&CORE->script(), &Script::programStopped,
                                         stateProgramStopped());

    stateProgramStopped()->addTransition(&CORE->script(), &Script::programStarted,
                                         stateProgramStarted());

    stateProgram()->start();

    connect(stateProgramStopped(), &QState::entered,
            this, &Frontend::sendProgramStatusAll);

    connect(stateProgramStarted(), &QState::entered,
            this, &Frontend::sendProgramStatusAll);

    connect(stateProgramPaused(), &QState::entered,
            this, &Frontend::sendProgramStatusAll);

    connect(stateProgramLoaded(), &QState::entered,
            this, &Frontend::sendProgramStatusAll);

    connect(stateProgramUnloaded(), &QState::entered,
            this, &Frontend::sendProgramStatusAll);

    connect(&CORE->script(), &Script::interfaceChanged,
            this, &Frontend::sendInterface, Qt::QueuedConnection);

    connect(&CORE->script(), &Script::interfaceSend,
            this, &Frontend::updateInterface, Qt::QueuedConnection);

    QTimer::singleShot(1000, this, &Frontend::signalUnhandledCacheClear);
}

void Frontend::addModelToSignalCache(Model::InterfaceSignalModel &model)
{
    QString key = model.object() + model.property();
    m_ifaceSignalCache[key] = model;
}

void Frontend::addModelToSignalUnhandledCache(Model::InterfaceSignalModel &model)
{
    model.setTime(QDateTime::currentDateTime().addSecs(5));
    QMutexLocker lock(CORE->script().signalMutex());
    m_ifaceSignalUnhandled << model;

    while(m_ifaceSignalUnhandled.count() > 255) {
        m_ifaceSignalUnhandled.removeLast();
    }
}

void Frontend::signalUnhandledCacheClear()
{
    QMutexLocker lock(CORE->script().signalMutex());
    if(!m_ifaceSignalUnhandled.count()) return;
    QDateTime current = QDateTime::currentDateTime();

    for(int i = 0; i < m_ifaceSignalUnhandled.count(); i++) {
        if(m_ifaceSignalUnhandled[i].time() <= current) {
            m_ifaceSignalUnhandled.removeAt(i);
        }
    }

    QTimer::singleShot(1000, this, &Frontend::signalUnhandledCacheClear);
}

QList<Model::InterfaceSignalModel> *Frontend::signalCache()
{
    return &m_ifaceSignalUnhandled;
}

Model::AccountModel Frontend::getAccountByClient(QWebSocket *client)
{
    QVariant sessionObj = client->property("session");
    Model::SessionModel sessionSlave = sessionObj.value<Model::SessionModel>();

    return sessionSlave.account();
}

void Frontend::processBinaryMessage(QByteArray message)
{
#ifdef QT_DEBUG
    CORE->log().debug("[IFACE] Frontend processBinaryMessage() called");
#endif


    QWebSocket *clientId = qobject_cast<QWebSocket *>(sender());
    QWebSocket* client = 0;

    foreach(client, m_clients) {
        if(client == clientId)
            break;
    }

    Request::Request request(message);

    Model::SessionModel session =
            CORE->data().findValidSessionByToken(request.sessionToken());

    // ADD A CHECK IF SESSION IS VALID BUT EXCLUDE LOGIN AND ACCOUNTREQUEST
    switch(request.type()) {
        case Request::Request::getRequestType("AccountsRequest"):
            if(request.sessionToken().isEmpty() || session.isValid()) {
                requestAccounts(request);
                return response(request, client);
            }
        break;

        case Request::Request::getRequestType("LoginRequest"):
            requestLogin(request, client);
            return response(request, client);
        break;
    }

    if(session.isValid()) {
        switch(request.type()) {
            case Request::Request::getRequestType("InterfaceSignalRequest"):
                requestIfaceSignal(request, client); break;

            case Request::Request::getRequestType("RolesRequest"):
                requestRoles(request); break;

            case Request::Request::getRequestType("LogoutRequest"):
                requestLogout(request, client); break;

            case Request::Request::getRequestType("AccountDeleteRequest"):
                requestAccountDelete(request, client); break;

            case Request::Request::getRequestType("AccountAddRequest"):
                requestAccountAdd(request, client); break;

            case Request::Request::getRequestType("AccountSaveRequest"):
                requestAccountSave(request, client); break;

            case Request::Request::getRequestType("ModulesRequest"):
                requestModules(request, client); break;

            case Request::Request::getRequestType("ProgramsRequest"):
                requestPrograms(request, client); break;

            case Request::Request::getRequestType("AddProgramRequest"):
                requestProgramAdd(request, session, client); break;

            case Request::Request::getRequestType("DeleteProgramRequest"):
                requestProgramDelete(request, client); break;

            case Request::Request::getRequestType("SaveProgramRequest"):
                requestProgramSave(request, client); break;

            case Request::Request::getRequestType("LogClearRequest"):
                requestLogClear(request, client); break;

            case Request::Request::getRequestType("LogsRequest"):
                requestLogs(request, client); break;

            case Request::Request::getRequestType("SessionGainMasterRequest"):
                requestSessionGainMaster(request, client); break;

            case Request::Request::getRequestType("ProgramStartRequest"):
                requestProgramStart(request, client); break;

            case Request::Request::getRequestType("ProgramStopRequest"):
                requestProgramStop(request, client); break;

            case Request::Request::getRequestType("ProgramPauseRequest"):
                requestProgramPause(request, client); break;

            case Request::Request::getRequestType("ProgramLoadRequest"):
                requestProgramLoad(request, client); break;

            case Request::Request::getRequestType("ProgramUnloadRequest"):
                requestProgramUnload(request, client); break;

            case Request::Request::getRequestType("ProgramCodeRequest"):
                requestProgramCode(request, client); break;

            case Request::Request::getRequestType("ProgramCodeSaveRequest"):
                requestProgramCodeSave(request, client); break;

            case Request::Request::getRequestType("InterfaceCodeRequest"):
                requestInterfaceCode(request, client); break;

            case Request::Request::getRequestType("InterfaceCodeSaveRequest"):
                requestInterfaceCodeSave(request, client); break;

            case Request::Request::getRequestType("ReportsRequest"):
                requestReports(request, client); break;

            case Request::Request::getRequestType("ReportDeleteRequest"):
                requestReportDelete(request, client); break;

            case Request::Request::getRequestType("InterfacesRequest"):
                requestInterfaces(request, client); break;

            case Request::Request::getRequestType("InterfaceDelRequest"):
                requestInterfaceDel(request, client); break;

            case Request::Request::getRequestType("InterfaceAddRequest"):
                requestInterfaceAdd(request, session, client); break;

            case Request::Request::getRequestType("InterfaceSavRequest"):
                requestInterfaceSav(request, client); break;


            case Request::Request::getRequestType("TemplateCodeRequest"):
                requestTemplateCode(request, client); break;

            case Request::Request::getRequestType("TemplateCodeSaveRequest"):
                requestTemplateCodeSave(request, client); break;

            case Request::Request::getRequestType("TemplatesRequest"):
                requestTemplates(request, client); break;

            case Request::Request::getRequestType("TemplateDelRequest"):
                requestTemplateDel(request, client); break;

            case Request::Request::getRequestType("TemplateAddRequest"):
                requestTemplateAdd(request, session, client); break;

            case Request::Request::getRequestType("TemplateSavRequest"):
                requestTemplateSav(request, client); break;

            default:
    #ifdef QT_DEBUG
                CORE->log().debug("Invalid request received with type: " +
                                  QString::number(request.type()));
    #endif
                request.setLastError("Invalid request");
        }
    } else {
        request.setLastError("Session invalid.");
        client->close(QWebSocketProtocol::CloseCodeNormal, "Session invalid.");
    }

    response(request, client);
}



void Frontend::socketDisconnected()
{
    QWebSocket *pClient = qobject_cast<QWebSocket *>(sender());

    disconnect(pClient, &QWebSocket::textMessageReceived, this, &Frontend::processTextMessage);
    disconnect(pClient, &QWebSocket::binaryMessageReceived, this, &Frontend::processBinaryMessage);
    disconnect(pClient, &QWebSocket::disconnected, this, &Frontend::socketDisconnected);
    disconnect(pClient, &QWebSocket::pong, this, &Frontend::pong);

    Request::LogoutRequest request;
    requestLogout(request, pClient);

    CORE->log().log("[IFACE] Frontend disconnected [" + pClient->peerAddress().toString() + "]");
    if (pClient) {
        m_clients.removeAll(pClient);
        pClient->deleteLater();
    }
}





void Frontend::ping()
{
#ifdef QT_DEBUG
    CORE->log().debug("[IFACE] PING send");
#endif
    QWebSocket *client;
    foreach(client, m_clients) {
        client->ping();
    }
}



void Frontend::pong()
{
#ifdef QT_DEBUG
    CORE->log().debug("[IFACE] PONG received");
#endif
    QWebSocket *client = qobject_cast<QWebSocket *>(sender());
    Model::SessionModel session =
            client->property("session").value<Model::SessionModel>();

    if(!session.token().isEmpty())
        CORE->data().updateSession(session.token());
}

} // namespace DTF

