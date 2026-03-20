#ifndef CORE_HPP
#define CORE_HPP

#include <QObject>

#include "Data.hpp"
#include "Log.hpp"
#include "Console.hpp"
#include "Config.hpp"
#include "Frontend.hpp"
#include "Devices.hpp"
#include "Script.hpp"
#include "Report.hpp"

namespace DTF
{

class Core
        : public QObject
{
    Q_OBJECT
public:
    explicit Core(QObject *parent = 0);

    IDataDriver &data();
    Config &config();
    Log &log();
    Console &console();
    Frontend &frontend();
    Devices &devices();
    Script &script();
    Report &report();

    static Core *instance;

    QMutex *mutex();

signals:
    void onShutdown();
    void postBootstrap();

private:
    Config m_config;
    Data m_data;
    Log  m_log;
    Console m_console;
    Frontend m_frontend;
    Devices m_devices;
    Script m_script;
    Report m_report;

    QMutex m_mutex;

public slots:
    bool bootstrap();
    void quit();
    bool exit(int returnCode);
    void autoloadProgram();
};

} // Namespace DTF

#define CORE DTF::Core::instance

#endif // CORE_HPP
