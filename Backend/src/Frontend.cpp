#include "Frontend.hpp"
#include "Core.hpp"
#include "ConfigChild.hpp"

#include <QTimer>

namespace DTF {



Frontend::Frontend(QObject *parent)
    : QObject(parent)
{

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



void Frontend::processBinaryMessage(QByteArray message)
{
#ifdef QT_DEBUG
    CORE->log().debug("[IFACE] Frontend processBinaryMessage() called");
#endif
    QWebSocket *client = qobject_cast<QWebSocket *>(sender());
}



void Frontend::socketDisconnected()
{
    QWebSocket *pClient = qobject_cast<QWebSocket *>(sender());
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
}

} // namespace DTF

