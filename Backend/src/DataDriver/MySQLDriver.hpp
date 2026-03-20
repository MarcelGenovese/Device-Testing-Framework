#ifndef DTF_DATADRIVER_MYSQLDRIVER_HPP
#define DTF_DATADRIVER_MYSQLDRIVER_HPP

#include "../IDataDriver.hpp"

#include <QSqlDatabase>
#include <QMutex>
#include <QObject>
#include "Model/AccountModel.hpp"
#include "Model/InterfaceModel.hpp"

namespace DTF {
namespace DataDriver {

class MySQLDriver
        : public QObject, public IDataDriver
{
  Q_OBJECT
public:
    explicit MySQLDriver(ConfigChild &config);
    virtual ~MySQLDriver() {}
    static IDataDriver* create(ConfigChild &config)
    {
        return new MySQLDriver(config);
    }

    bool getConnection();

    QSqlDatabase &getDb();


private:
    ConfigChild m_config;
    QSqlDatabase m_db;
    QString m_lastError;
    QMutex m_mutex;
    void reconnect();

    // IDataDriver interface
public:
    void destroy();
    QString lastError();

    Model::AccountModel findAccountById(quint32 id);
    Model::AccountModel findAccountByUsername(QString username);
    QList<Model::AccountModel> findAllAccounts();
    bool deleteAccount(Model::AccountModel &account);
    bool saveAccount(Model::AccountModel &account);
    bool addAccount(Model::AccountModel &account);
    bool updateAccountLastLogin(Model::AccountModel &account);
    void getSaltForAccount(Model::AccountModel &account);
    Model::SessionModel createMasterSession(Model::AccountModel &account);
    Model::SessionModel createSession(Model::AccountModel &account);
    Model::SessionModel findValidSessionByAccount(Model::AccountModel &account);
    Model::SessionModel findValidSessionByToken(QString token);
    void deleteExpiredSessions();
    Model::SessionModel findValidMasterSession();
    bool deleteSessionByToken(QString token);
    bool updateSession(QString token);
    QList<Model::RoleModel> findAllRoles();
    Model::RoleModel findRoleById(quint8 id);
    QList<Model::ProgramModel> findAllPrograms();
    QList<Model::ProgramModel> findAllModules();
    bool deleteProgram(Model::ProgramModel &program);
    bool saveProgram(Model::ProgramModel &program);
    bool addProgram(Model::ProgramModel &program);
    Model::ProgramModel findProgramByName(QString name);
    Model::ProgramModel findModuleByName(QString name);
    QList<Model::LogModel> getLogsByFilter(Model::FilterModel filter);
    bool addLog(Model::LogModel &log);
    bool clearLog();
    Model::SessionModel findValidSlaveSession();
    bool slaveSessionToMaster(QString token);
    bool masterSessionToSlave(QString token);
    QString getProgramCodeById(quint32 id);
    bool autoloadProgram(Model::ProgramModel program);
    Model::ProgramModel findAutoloadProgram();
    bool setProgramCodeById(Model::ProgramModel model);
    QString getModuleCodeByName(QString moduleName);
    Model::ReportModel createReport(Model::ReportModel &report);
    bool finishReport(Model::ReportModel &report);
    Model::TestModel createTest(Model::TestModel &test);
    bool finishTest(Model::TestModel &test);
    QList<Model::ReportModel> getReportsByFilter(Model::FilterModel filter);
    bool deleteReport(Model::ReportModel &model);
    Model::ReportModel findReportById(quint32 reportId);
    Model::TestModel findTestById(quint32 testId);
    QList<Model::TestModel> findTestsByReport(Model::ReportModel report);

    QList<Model::InterfaceModel> findAllInterfaces();
    Model::InterfaceModel findInterfaceByName(QString interfaceName);
    bool deleteInterface(Model::InterfaceModel &iface);
    bool addInterface(Model::InterfaceModel &iface);
    bool saveInterface(Model::InterfaceModel &iface);
    QString getInterfaceCodeById(quint32 id);
    bool setInterfaceCodeById(Model::InterfaceModel model);

    QList<Model::TemplateModel> findAllTemplates();
    Model::TemplateModel findTemplateByName(QString interfaceName);
    bool deleteTemplate(Model::TemplateModel &iface);
    bool addTemplate(Model::TemplateModel &iface);
    bool saveTemplate(Model::TemplateModel &interfacel);
    QString getTemplateCodeById(quint32 id);
    bool setTemplateCodeById(Model::TemplateModel model);
};

} // namespace DataDriver
} // namespace DTF

#endif // DTF_DATADRIVER_MYSQLDRIVER_HPP
