#ifndef DTF_DATA_HPP
#define DTF_DATA_HPP

#include <QObject>
#include <QTimer>
#include <QMap>

#include "ConfigChild.hpp"
#include "IDataDriver.hpp"

namespace DTF {

class Data
        : public QObject
{
    Q_OBJECT
public:
    explicit Data(QObject *parent = 0);
    ~Data();
    bool loadDriver(ConfigChild driverConfigChild);
    bool init();
    bool driverExists(const QString driver);

    IDataDriver &db();

    QString lastError();

private slots:
    void gc();

private:
    void registerDriver(QString type, IDataDriver::pCreateDataDriver pCreate);
    QMap<QString, IDataDriver::pCreateDataDriver> m_driverCreateFunctions;

    IDataDriver *m_driver = 0;

    QTimer  m_gc;

    QString m_lastError;
};

} // namespace DTF

#endif // DTF_DATA_HPP
