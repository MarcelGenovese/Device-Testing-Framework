#ifndef DTF_QMLPROVIDER_HPP
#define DTF_QMLPROVIDER_HPP

#include <QObject>
#include <QString>

namespace DTF {

class QmlProvider : public QObject
{
    Q_OBJECT
public:
    explicit QmlProvider(QObject *parent = 0);
    Q_INVOKABLE void property(QString objectName, QString property, QString value);
    Q_INVOKABLE void signal(QString objectName, QString signal, QString parameter);
    Q_INVOKABLE void signal(QString signal, QString parameter);
    Q_INVOKABLE void signal(QString signal);
signals:

public slots:
};

} // namespace DTF

#endif // DTF_QMLPROVIDER_HPP
