#include "Core.hpp"
#include <QDebug>
#include "Model/ReportModel.hpp"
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
    // Initialize console object
    switch(m_console.init()) {
    case Console::ERR:
    case Console::PARAM_MISSING:
        log().fatal("[Console] " + m_console.lastError());
        return EXIT_FAILURE;
        break;

    case Console::HELP_REQUESTED:
    case Console::VERSION_REQUESTED:
       qDebug() << "Git version: " << GIT_VERSION;
       quit();
       return false;

    case Console::OK:
        ;
    }

    log() << "[CORE] Starting application";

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

    // Initialize log objects
    log() << "[CORE] Loading logging drivers";
    if(!m_log.loadDrivers(config().get("logging"))) {
        log().fatal("[LOG] " + m_log.lastError());
        return exit(EXIT_FAILURE);
    }
    // @TODO Log into data backend (i.e. MySQL) via IDataDriver

    // Initialize devices
    m_devices.loadDevices(m_config.getDevices());

    // Initialize frontend
    if(!frontend().load(config().get("frontend"))) {
        return exit(EXIT_FAILURE);
    }

    // Autoload program
    QTimer::singleShot(0, this, &Core::autoloadProgram);

    emit postBootstrap();

    return true;
}



void Core::quit()
{
    emit onShutdown();
    devices().shutdown();

    qApp->quit();
}



bool Core::exit(int returnCode)
{
    emit onShutdown();
    script().engine()->abortEvaluation();
    devices().shutdown();

    qApp->exit(returnCode);
    return false;
}

void Core::autoloadProgram()
{
    // Autoload program
    Model::ProgramModel program = data().findAutoloadProgram();
    if(program.id()) {
        log() << "[CORE] Loading autoload program " + program.name();
        if(!CORE->script().loadProgram(program)) {
            log().error("[CORE] Error loading autoload program " + program.name());
            log().warning("[SCRIPT] " + program.name() + ": " + script().lastError());
        } else {
            CORE->script().startProgram();
        }
    }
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

Devices &Core::devices()
{
    return m_devices;
}

Script &Core::script()
{
    return m_script;
}

Report &Core::report()
{
    return m_report;
}

QMutex *Core::mutex()
{
    return &m_mutex;
}



} // Namespace DTF
