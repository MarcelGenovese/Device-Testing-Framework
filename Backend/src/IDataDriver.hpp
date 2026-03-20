#ifndef IDATADRIVER
#define IDATADRIVER

#include <QString>

#include "ConfigChild.hpp"
#include "Model/AccountModel.hpp"
#include "Model/SessionModel.hpp"
#include "Model/RoleModel.hpp"
#include "Model/ProgramModel.hpp"
#include "Model/LogModel.hpp"
#include "Model/FilterModel.hpp"
#include "Model/ReportModel.hpp"
#include "Model/TestModel.hpp"
#include "Model/InterfaceModel.hpp"
#include "Model/TemplateModel.hpp"

namespace DTF {

class IDataDriver
{

public:
    typedef  IDataDriver* (*pCreateDataDriver)(ConfigChild &config);

    virtual bool getConnection() = 0;
    virtual void destroy() = 0;

    virtual QString lastError() = 0;

    virtual Model::AccountModel findAccountById(quint32 id) = 0;
    virtual Model::AccountModel findAccountByUsername(QString username) = 0;
    virtual QList<Model::AccountModel> findAllAccounts() = 0;
    virtual QList<Model::ProgramModel> findAllPrograms() = 0;
    virtual QList<Model::ProgramModel> findAllModules() = 0;
    virtual QList<Model::RoleModel> findAllRoles() = 0;
    virtual bool deleteAccount(Model::AccountModel &account) = 0;
    virtual bool saveAccount(Model::AccountModel &account) = 0;
    virtual bool addAccount(Model::AccountModel &account) = 0;
    virtual bool updateAccountLastLogin(Model::AccountModel &account) = 0;
    virtual void getSaltForAccount(Model::AccountModel &account) = 0;
    virtual void deleteExpiredSessions() = 0;
    virtual Model::SessionModel createMasterSession(Model::AccountModel &account) = 0;
    virtual Model::SessionModel createSession(Model::AccountModel &account) = 0;
    virtual Model::SessionModel findValidSessionByAccount(Model::AccountModel &account) = 0;
    virtual Model::SessionModel findValidSessionByToken(QString token) = 0;
    virtual Model::SessionModel findValidMasterSession() = 0;
    virtual Model::SessionModel findValidSlaveSession() = 0;
    virtual bool slaveSessionToMaster(QString token) = 0;
    virtual bool masterSessionToSlave(QString token) = 0;
    virtual bool deleteSessionByToken(QString token) = 0;
    virtual bool updateSession(QString token) = 0;
    virtual Model::RoleModel findRoleById(quint8 id) = 0;
    virtual bool deleteProgram(Model::ProgramModel &program) = 0;
    virtual bool saveProgram(Model::ProgramModel &program) = 0;
    virtual bool addProgram(Model::ProgramModel &program) = 0;
    virtual Model::ProgramModel findProgramByName(QString name) = 0;
    virtual Model::ProgramModel findModuleByName(QString name) = 0;
    virtual QList<Model::LogModel> getLogsByFilter(Model::FilterModel filter) = 0;
    virtual bool addLog(Model::LogModel &log) = 0;
    virtual bool clearLog() = 0;
    virtual QString getProgramCodeById(quint32 id) = 0;
    virtual QString getModuleCodeByName(QString moduleName) = 0;
    virtual bool setProgramCodeById(Model::ProgramModel model) = 0;
    virtual bool autoloadProgram(Model::ProgramModel program) = 0;
    virtual Model::ProgramModel findAutoloadProgram() = 0;
    virtual Model::ReportModel createReport(Model::ReportModel &report) = 0;
    virtual bool finishReport(Model::ReportModel &report) = 0;
    virtual Model::TestModel createTest(Model::TestModel &test) = 0;
    virtual bool finishTest(Model::TestModel &test) = 0;
    virtual QList<Model::ReportModel> getReportsByFilter(Model::FilterModel filter) = 0;
    virtual bool deleteReport(Model::ReportModel &report) = 0;
    virtual Model::ReportModel findReportById(quint32 reportId) = 0;
    virtual Model::TestModel findTestById(quint32 testId) = 0;
    virtual QList<Model::TestModel> findTestsByReport(Model::ReportModel report) = 0;
    virtual QList<Model::InterfaceModel> findAllInterfaces() = 0;
    virtual Model::InterfaceModel findInterfaceByName(QString interfaceName) = 0;
    virtual bool deleteInterface(Model::InterfaceModel &iface) = 0;
    virtual bool addInterface(Model::InterfaceModel &iface) = 0;
    virtual bool saveInterface(Model::InterfaceModel &iface) = 0;
    virtual QString getInterfaceCodeById(quint32 id) = 0;
    virtual bool setInterfaceCodeById(Model::InterfaceModel model) = 0;

    virtual QList<Model::TemplateModel> findAllTemplates() = 0;
    virtual Model::TemplateModel findTemplateByName(QString interfaceName) = 0;
    virtual bool deleteTemplate(Model::TemplateModel &iface) = 0;
    virtual bool addTemplate(Model::TemplateModel &iface) = 0;
    virtual bool saveTemplate(Model::TemplateModel &iface) = 0;
    virtual QString getTemplateCodeById(quint32 id) = 0;
    virtual bool setTemplateCodeById(Model::TemplateModel model) = 0;
};

} // namsepace DTF

#endif // IDATADRIVER
