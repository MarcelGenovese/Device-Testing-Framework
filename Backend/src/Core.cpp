#include "Core.hpp"
#include <QDebug>

namespace DTF
{


Core *Core::instance = 0;



Core::Core(QObject *parent)
    : QObject(parent)
{
    instance = this;

    connect(&m_log, &Log::fatalRaised, this, &Core::exit);
}



bool Core::bootstrap()
{
    log() << "[CORE] Starting application";

    // Initialize console object
    switch(m_console.init()) {
    case Console::ERROR:
    case Console::PARAM_MISSING:
        log().fatal("[Console] " + m_console.lastError());
        break;

    case Console::HELP_REQUESTED:
    case Console::VERSION_REQUESTED:
        quit();

    case Console::OK:
        ;
    }

    // Load initial configuration
    log() << "[CORE] Loading configuration file";
    if(!m_config.loadConfig(Config::XML)) {
        log().fatal("[CONFIG] " + m_config.lastError());
        return exit(EXIT_FAILURE);
    }

    // Initialize database
    log() << "[CORE] Loading data connection";
    m_data.init();
    if(!m_data.loadDriver(config().get("data"))) {
        log().fatal("[DATA] " + m_data.lastError());
        return exit(EXIT_FAILURE);
    }
    if(!data().getConnection()) {
        log().fatal("[DATA] " + data().lastError());
        return exit(EXIT_FAILURE);
    }

    // Initalize log objects


    return true;
}



void Core::quit()
{
    qApp->quit();
}



bool Core::exit(int returnCode)
{
    qApp->exit(returnCode);
    return false;
}



IDataDriver &Core::data()
{
    return m_data.db();
}

Config &Core::config()
{
    return m_config;
}



Log &Core::log()
{
    return m_log;
}



Console &Core::console()
{
    return m_console;
}



Frontend &Core::frontend()
{
    return m_frontend;
}



} // Namespace DTF
