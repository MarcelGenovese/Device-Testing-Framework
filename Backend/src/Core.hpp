#ifndef CORE_HPP
#define CORE_HPP

#include <QObject>

#include "Data.hpp"
#include "Log.hpp"
#include "Console.hpp"
#include "Config.hpp"
#include "Frontend.hpp"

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

    static Core *instance;

private:
    Config m_config;
    Data m_data;
    Log  m_log;
    Console m_console;
    Frontend m_frontend;

public slots:
    bool bootstrap();
    void quit();
    bool exit(int returnCode);
};

} // Namespace DTF

#define CORE DTF::Core::instance

#endif // CORE_HPP
