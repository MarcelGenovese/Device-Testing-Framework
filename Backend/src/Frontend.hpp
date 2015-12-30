#ifndef DTF_FRONTEND_HPP
#define DTF_FRONTEND_HPP

#include <QObject>
#include <QWebSocketServer>
#include <QWebSocket>
#include <QList>
#include <QByteArray>
#include <QTimer>
#include "ConfigChild.hpp"



namespace DTF {



class Frontend : public QObject
{
    Q_OBJECT
public:
    explicit Frontend(QObject *parent = 0);
    ~Frontend();
    bool load(ConfigChild config);

signals:

public slots:
    void onNewConnection();
    void processTextMessage(QString message);
    void processBinaryMessage(QByteArray message);
    void socketDisconnected();

private:
    QWebSocketServer *m_server = 0;
    QList<QWebSocket*> m_clients;

    QTimer      m_ping;

private slots:
    void ping();
    void pong();

};

} // namespace DTF

#endif // DTF_FRONTEND_HPP
