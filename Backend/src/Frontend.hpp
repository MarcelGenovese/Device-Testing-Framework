#ifndef DTF_FRONTEND_HPP
#define DTF_FRONTEND_HPP

#include <QObject>
#include <QWebSocketServer>
#include <QWebSocket>
#include <QList>
#include <QByteArray>
#include <QTimer>
#include <QList>
#include <QStateMachine>
#include "ConfigChild.hpp"

#include "Request/Request.hpp"
#include "Model/SessionModel.hpp"
#include "Model/InterfaceSignalModel.hpp"
#include "Request/DebugLogRequest.hpp"

namespace DTF {



class Frontend : public QObject
{
    Q_OBJECT
public:
    explicit Frontend(QObject *parent = 0);
    ~Frontend();
    bool load(ConfigChild config);

    QStateMachine *stateProgram();
    QState *stateProgramLoaded();
    QState *stateProgramUnloaded();
    QState *stateProgramStarted();
    QState *stateProgramStopped();
    QState *stateProgramPaused();

    QList<QWebSocket*> &clients();

    QList<Model::InterfaceSignalModel> *signalCache();

    Model::AccountModel getAccountByClient(QWebSocket *client);

signals:

public slots:
    void onNewConnection();
    void processTextMessage(QString message);
    void processBinaryMessage(QByteArray message);
    void socketDisconnected();

    void sendProgramStatus(QWebSocket *client);
    void sendProgramStatusAll();
    void sendInterface();
    void sendInterfaceClient(QWebSocket* client);
    void updateInterface();
    void sendLog(Request::DebugLogRequest &request);
    void scriptPrintToLog(QString text);

    void programException();

private slots:
    void disconnectQueue();

private:
    QWebSocketServer *m_server = 0;
    QList<QWebSocket*> m_clients;

    QTimer      m_ping;

    void response(Request::Request &request, QWebSocket *client);
    void responseAll(Request::Request &request);

    void requestIfaceSignal(Request::Request &request, QWebSocket *client);
    void requestModules(Request::Request &request, QWebSocket *client);
    void requestPrograms(Request::Request &request, QWebSocket *client);
    void requestRoles(Request::Request &request);
    void requestAccounts(Request::Request &request);
    void requestLogin(Request::Request &request, QWebSocket *client);
    void requestLogout(Request::Request &request, QWebSocket *client);
    void requestAccountSave(Request::Request &request, QWebSocket *client);
    void requestAccountAdd(Request::Request &request, QWebSocket *client);
    void requestAccountDelete(Request::Request &request, QWebSocket *client);
    void requestSalt(Request::Request &request);
    void requestProgramSave(Request::Request &request, QWebSocket *client);
    void requestProgramAdd(Request::Request &request, Model::SessionModel &session, QWebSocket *client);
    void requestProgramDelete(Request::Request &request, QWebSocket *client);
    void requestLogs(Request::Request &request, QWebSocket *client);
    void requestLogClear(Request::Request &request, QWebSocket *client);
    void requestSessionGainMaster(Request::Request &request, QWebSocket *client);
    void requestProgramStart(Request::Request &request, QWebSocket *client);
    void requestProgramStop(Request::Request &request, QWebSocket *client);
    void requestProgramPause(Request::Request &request, QWebSocket *client);
    void requestProgramLoad(Request::Request &request, QWebSocket *client);
    void requestProgramUnload(Request::Request &request, QWebSocket *client);
    void requestProgramCode(Request::Request &request, QWebSocket *client);
    void requestProgramCodeSave(Request::Request &request, QWebSocket *client);
    void requestReports(Request::Request &request, QWebSocket *client);
    void requestReportDelete(Request::Request &request, QWebSocket *client);

    void requestInterfaces(Request::Request &request, QWebSocket *client);
    void requestInterfaceDel(Request::Request &request, QWebSocket *client);
    void requestInterfaceAdd(Request::Request &request, Model::SessionModel &session, QWebSocket *client);
    void requestInterfaceSav(Request::Request &request, QWebSocket *client);
    void requestInterfaceCode(Request::Request &request, QWebSocket *client);
    void requestInterfaceCodeSave(Request::Request &request, QWebSocket *client);

    void requestTemplates(Request::Request &request, QWebSocket *client);
    void requestTemplateDel(Request::Request &request, QWebSocket *client);
    void requestTemplateAdd(Request::Request &request, Model::SessionModel &session, QWebSocket *client);
    void requestTemplateSav(Request::Request &request, QWebSocket *client);
    void requestTemplateCode(Request::Request &request, QWebSocket *client);
    void requestTemplateCodeSave(Request::Request &request, QWebSocket *client);

    QStateMachine m_stateProgram;
    QState m_stateProgramLoaded;
    QState m_stateProgramUnloaded;
    QState m_stateProgramStarted;
    QState m_stateProgramStopped;
    QState m_stateProgramPaused;

    void initStateMachine();

    QMap<QString, Model::InterfaceSignalModel> m_ifaceSignalCache;
    QList<Model::InterfaceSignalModel> m_ifaceSignalUnhandled;

    void addModelToSignalCache(Model::InterfaceSignalModel &model);
    void addModelToSignalUnhandledCache(Model::InterfaceSignalModel &model);
    void signalUnhandledCacheClear();

private slots:
    void ping();
    void pong();

};

} // namespace DTF

#endif // DTF_FRONTEND_HPP
