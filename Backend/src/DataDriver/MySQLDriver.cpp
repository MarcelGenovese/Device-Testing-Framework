#include "MySQLDriver.hpp"
#include "../Core.hpp"
#include <QSqlError>
#include <QSqlQuery>
#include <QSqlDriver>
#include <QUuid>
#include <QTimer>

namespace DTF {
namespace DataDriver {


MySQLDriver::MySQLDriver(ConfigChild &config)
  :m_config(config)
{
  m_db = QSqlDatabase::addDatabase("QMYSQL");
  m_db.setHostName(config["host"].value().toString());
  m_db.setUserName(config["user"].value().toString());
  m_db.setPassword(config["pass"].value().toString());
  m_db.setPort(config["port"].value().toUInt());
  m_db.setDatabaseName(config["db"].value().toString());
  m_db.setConnectOptions("MYSQL_OPT_RECONNECT=1");
}

bool MySQLDriver::getConnection()
{
  QMutexLocker lock(&m_mutex);

  if(m_db.isOpen() && !QSqlQuery("SELECT null;").exec()) {
    CORE->log().warning("[DATA] Connection to mysql database lost");
    m_db.close();

    reconnect();
  } else if(!m_db.open()) {
    CORE->log() << "[DATA] Connecting to mysql database on " + m_db.hostName();
    QString password = (m_config["pass"].value().toString().length())
        ? "yes" : "no";

    m_lastError = "Cannot connect to mysql database [" +
        m_config["user"].value().toString() + "@" +
        m_config["host"].value().toString() + ":" +
        m_config["port"].value().toString() +
        "] using password: " + password + " " + m_db.lastError().text();

    return false;
  }

  return true;
}

QSqlDatabase &MySQLDriver::getDb()
{
  return m_db;
}

void MySQLDriver::reconnect()
{
  bool retVal = getConnection();

  if(!retVal) {
    CORE->log().warning("[DATA] " + lastError());
    if(m_config["reconnect"].value().toUInt()) {
      CORE->log().info("[DATA] Reconnecting in " +
                       m_config["reconnect"].value().toString() + " seconds");
      QTimer::singleShot(m_config["reconnect"].value().toUInt()*1000,
          this, &MySQLDriver::reconnect);
    } else {
      CORE->log().fatal("[DATA] error no value configured in [data][reconnect]");
    }
  }
}

void MySQLDriver::destroy()
{
  delete this;
}

Model::AccountModel MySQLDriver::findAccountById(quint32 id)
{
    QMutexLocker lock(&m_mutex);
    Model::AccountModel model;

    QSqlQuery sql;
    sql.prepare(QString("SELECT id,") +
                "username," +
                "password," +
                "salt," +
                "created," +
                "last_login," +
                "first_name,"+
                "last_name,"+
                "initials,"+
                "role "+
                "FROM account " +
                "WHERE `id` = :id;");

    sql.bindValue(":id", id);
    if(!sql.exec()) {
        model.setLastError(sql.lastError().text());
        return model;
    }

    while(sql.next()) {
        model.setId(sql.value(0).toUInt());
        model.setUsername(sql.value(1).toString());
        model.setPassword(sql.value(2).toString());
        model.setSalt(sql.value(3).toString());
        model.setCreated(sql.value(4).toDateTime());
        model.setLastLogin(sql.value(5).toDateTime());
        model.setFirstName(sql.value(6).toString());
        model.setLastName(sql.value(7).toString());
        model.setInitials(sql.value(8).toString());

        lock.unlock();
        model.setRole(findRoleById(sql.value(9).toUInt()));
        lock.relock();
    }

    return model;
}



Model::AccountModel MySQLDriver::findAccountByUsername(QString username)
{
    QMutexLocker lock(&m_mutex);
    Model::AccountModel model;

    QSqlQuery sql;
    sql.prepare(QString("SELECT id,") +
                "username," +
                "password," +
                "salt," +
                "created," +
                "last_login," +
                "first_name,"+
                "last_name,"+
                "initials,"+
                "role "+
                "FROM account " +
                "WHERE `username` = :username;");

    sql.bindValue(":username", username);
    if(!sql.exec()) {
        model.setLastError(sql.lastError().text());
        m_lastError = sql.lastError().text();
        return model;
    }

    while(sql.next()) {
        model.setId(sql.value(0).toUInt());
        model.setUsername(sql.value(1).toString());
        model.setPassword(sql.value(2).toString());
        model.setSalt(sql.value(3).toString());
        model.setCreated(sql.value(4).toDateTime());
        model.setLastLogin(sql.value(5).toDateTime());
        model.setFirstName(sql.value(6).toString());
        model.setLastName(sql.value(7).toString());
        model.setInitials(sql.value(8).toString());

        lock.unlock();
        model.setRole(findRoleById(sql.value(9).toUInt()));
        lock.relock();
    }

    return model;
}

QList<Model::AccountModel> MySQLDriver::findAllAccounts()
{
    QMutexLocker lock(&m_mutex);
    QList<Model::AccountModel> result;

    QSqlQuery sql;
    sql.prepare(QString("SELECT id,") +
                "username," +
                "password," +
                "salt," +
                "created," +
                "last_login," +
                "first_name,"+
                "last_name,"+
                "initials,"+
                "role "
                "FROM account ORDER BY username;");

    if(!sql.exec()) {
        m_lastError = sql.lastError().text();
        qDebug() << m_lastError;
        return result;
    }

    while(sql.next()) {
        Model::AccountModel model;
        model.setId(sql.value(0).toUInt());
        model.setUsername(sql.value(1).toString());
        model.setPassword(sql.value(2).toString());
        model.setSalt(sql.value(3).toString());
        model.setCreated(sql.value(4).toDateTime());
        model.setLastLogin(sql.value(5).toDateTime());
        model.setFirstName(sql.value(6).toString());
        model.setLastName(sql.value(7).toString());
        model.setInitials(sql.value(8).toString());

        lock.unlock();
        model.setRole(findRoleById(sql.value(9).toUInt()));
        lock.relock();

        result << model;
    }

    return result;
}


bool MySQLDriver::deleteAccount(Model::AccountModel &account)
{
    QMutexLocker lock(&m_mutex);
    Model::AccountModel model;

    QSqlQuery sql;
    sql.prepare(QString("DELETE FROM account ") +
                "WHERE `id` = :id;");

    sql.bindValue(":id", account.id());
    if(!sql.exec()) {
        model.setLastError(sql.lastError().text());
        return false;
    }

    account = Model::AccountModel();
    return true;
}

bool MySQLDriver::saveAccount(Model::AccountModel &account)
{
    Q_UNUSED(account)
    bool exists = false;

    // Check if account exists
    if(account.id()) {
        Model::AccountModel model = findAccountById(account.id());
        if(model.lastError().length()) {
            m_lastError = model.lastError();
            return false;
        }

        if(!model.id()) {
            account.setLastError("Account not found " + account.username());
            return false;
        }

        exists = (bool)account.id();
    } else {
        account.setLastError("No account id set.");
        return false;
    }

    if(!exists) {
        account.setLastError("Account not found with id " + account.id());
        return false;
    }

    // If account found, persist data
    QMutexLocker lock(&m_mutex);
    QSqlQuery sql;
    QString sqlString = QString("UPDATE account SET ") +
            "username=:username,";

    if(!account.password().isEmpty()) {
        sqlString = sqlString + QString("password=:password,");
        account.setPasswordByHash(account.password());
        sql.bindValue(":password",  account.password());
    }

    sqlString = sqlString + QString("first_name=:firstName,") +
            "last_name=:lastName," +
            "initials=:initials," +
            "role=:role" +
            " WHERE id = :id;";


    sql.prepare(sqlString);

    if(!account.password().isEmpty())
        sql.bindValue(":password",  account.password());
    sql.bindValue(":id",        account.id());
    sql.bindValue(":username",  account.username());  
    sql.bindValue(":firstName", account.firstName());
    sql.bindValue(":lastName",  account.lastName());
    sql.bindValue(":initials",  account.initials());
    sql.bindValue(":role",      account.role().id());

    if(!sql.exec()) {
        m_lastError = sql.lastError().text();
        qDebug() << m_lastError;
        return false;
    }

    return true;
}


bool MySQLDriver::addAccount(Model::AccountModel &account)
{
    bool exists = true;

    // Check if account exists
    if(!account.username().isEmpty()) {
        Model::AccountModel model = findAccountByUsername(account.username());
        if(model.lastError().length()) {
            m_lastError = model.lastError();
            return false;
        }

        if(model.id()) {
            account.setLastError("Account already exists " + account.username());
            return false;
        }

        exists = (bool)account.id();
    } else {
        account.setLastError("No account username set.");
        return false;
    }

    if(exists) {
        account.setLastError("Account already exists " + account.username());
        return false;
    }

    // If account not exist, persist data
    QMutexLocker lock(&m_mutex);
    QSqlQuery sql;
    QString sqlString = QString("INSERT INTO account (username, password, salt,"
                                "first_name, last_name, initials,"
                                "role) VALUES(") +
            ":username," +
            ":password," +
            ":salt," +
            ":firstName," +
            ":lastName," +
            ":initials," +
            ":role" +
            ");";


    sql.prepare(sqlString);

    account.setSalt("NOTIM");
    account.setPasswordByHash(account.password());
    sql.bindValue(":password",  account.password());
    sql.bindValue(":username",  account.username());
    sql.bindValue(":salt",      account.salt());
    sql.bindValue(":firstName", account.firstName());
    sql.bindValue(":lastName",  account.lastName());
    sql.bindValue(":initials",  account.initials());
    sql.bindValue(":role",      account.role().id());

    if(!sql.exec()) {
        m_lastError = sql.lastError().text();
        qDebug() << m_lastError;
        return false;
    }

    return true;
}

QString MySQLDriver::lastError()
{
    QString error = m_lastError;
    m_lastError = "";

    return error;
}

bool MySQLDriver::updateAccountLastLogin(Model::AccountModel &account)
{
    QMutexLocker lock(&m_mutex);

    QSqlQuery sql;
    sql.prepare(QString("UPDATE account SET last_login = ") +
                        "CURRENT_TIMESTAMP WHERE id = :id;");

    sql.bindValue(":id", account.id());

    if(!sql.exec()) {
        m_lastError = sql.lastError().text();
        return false;
    }

    return true;
}

void MySQLDriver::getSaltForAccount(Model::AccountModel &account)
{
    QMutexLocker lock(&m_mutex);

    QSqlQuery sql;
    sql.prepare(QString("SELECT salt ") +
                "FROM account " +
                "WHERE username = :username;");

    sql.bindValue(":username", account.username());
    if(!sql.exec()) {
        m_lastError = sql.lastError().text();
        account.setLastError(m_lastError);
        return;
    }

    if(!sql.size()) {
        account.setLastError(tr("Login invalid"));
        return;
    }

    while(sql.next())
        account.setSalt(sql.value(0).toString());
}

Model::SessionModel MySQLDriver::createMasterSession(Model::AccountModel &account)
{
    Model::SessionModel session;
    QMutexLocker lock(&m_mutex);

    quint32 sessionTimeout = CORE->config().get("frontend")
            .findChildByKey("sessionTimeout")->value().toInt();

    session.setToken(QUuid::createUuid().toString());
    session.setAccount(account);
    session.setMaster();
    //session.setExpire(); // Calculated via sql query

    QSqlQuery sql;
    sql.prepare(QString("INSERT INTO session (token, account, expire, master) ") +
                        "VALUES (:token, :id, " +
                        "DATE_ADD(NOW(), INTERVAL :expire second)" +
                        ", :master);");

    sql.bindValue(":token",  session.token());
    sql.bindValue(":id",     session.account().id());
    sql.bindValue(":expire", sessionTimeout);
    sql.bindValue(":master", session.isMaster());

    if(!sql.exec()) {
        m_lastError = sql.lastError().text();
        return Model::SessionModel();
    }

    lock.unlock();
    session = findValidSessionByToken(session.token());
    lock.relock();
    if(session.token().isEmpty()) // Error ocured ...
        return Model::SessionModel();

    return session;
}

Model::SessionModel MySQLDriver::createSession(Model::AccountModel &account)
{
    Model::SessionModel session;
    QMutexLocker lock(&m_mutex);

    quint32 sessionTimeout = CORE->config().get("frontend")
            .findChildByKey("sessionTimeout")->value().toInt();

    session.setToken(QUuid::createUuid().toString());
    session.setAccount(account);
    //session.setExpire(); // Calculated via sql query

    QSqlQuery sql;
    sql.prepare(QString("INSERT INTO session (token, account, expire, master) ") +
                        "VALUES (:token, :id, " +
                        "DATE_ADD(NOW(), INTERVAL :expire second)" +
                        ", :master);");

    sql.bindValue(":token",  session.token());
    sql.bindValue(":id",     session.account().id());
    sql.bindValue(":expire", sessionTimeout);
    sql.bindValue(":master", session.isMaster());

    if(!sql.exec()) {
        m_lastError = sql.lastError().text();
        return Model::SessionModel();
    }

    lock.unlock();
    session = findValidSessionByToken(session.token());
    lock.relock();
    if(session.token().isEmpty()) // Error ocured ...
        return Model::SessionModel();

    return session;
}

Model::SessionModel MySQLDriver::findValidSessionByAccount(Model::AccountModel &account)
{
    QMutexLocker lock(&m_mutex);
    Model::SessionModel model;

    QSqlQuery sql;
    sql.prepare(QString("SELECT token, account, expire, master FROM session ") +
                        "WHERE account = :id AND expire >= NOW() " +
                        "ORDER BY expire DESC LIMIT 1;");

    sql.bindValue(":id", account.id());
    if(!sql.exec()) {
        m_lastError = sql.lastError().text();
        return model;
    }

    while(sql.next()) {
        model.setToken(sql.value(0).toString());
        model.setExpire(sql.value(2).toDateTime());
        if(sql.value(3).toBool())
            model.setMaster();

        model.setValid();
    }

    if(!model.token().isEmpty()) model.setAccount(account);

    return model;
}

Model::SessionModel MySQLDriver::findValidSessionByToken(QString token)
{
    QMutexLocker lock(&m_mutex);
    Model::SessionModel model;

    QSqlQuery sql;
    sql.prepare(QString("SELECT token, account, expire, master FROM session ") +
                        "WHERE token = :token AND expire >= NOW() " +
                        "ORDER BY expire DESC LIMIT 1;");

    sql.bindValue(":token", token);
    if(!sql.exec()) {
        m_lastError = sql.lastError().text();
        return model;
    }

    quint32 accountId = 0;
    while(sql.next()) {
        model.setToken(sql.value(0).toString());
        accountId = sql.value(1).toUInt();
        model.setExpire(sql.value(2).toDateTime());
        if(sql.value(3).toBool())
            model.setMaster();

        model.setValid();
    }

    lock.unlock();
    model.setAccount(findAccountById(accountId));
    lock.relock();
    if(!model.account().id()) // Session user not valid
        return Model::SessionModel();

    return model;
}

void MySQLDriver::deleteExpiredSessions()
{
    QMutexLocker lock(&m_mutex);

    QSqlQuery sql;
    sql.prepare(QString("DELETE from session WHERE expire < NOW();"));
    sql.exec();
}

Model::SessionModel MySQLDriver::findValidMasterSession()
{
    QMutexLocker lock(&m_mutex);
    Model::SessionModel model;

    QSqlQuery sql;
    sql.prepare(QString("SELECT token, account, expire, master FROM session ") +
                        "WHERE master = 1 AND expire >= NOW() " +
                        "ORDER BY expire DESC LIMIT 1;");

    if(!sql.exec()) {
        m_lastError = sql.lastError().text();
        return model;
    }

    quint32 accountId = 0;
    while(sql.next()) {
        model.setToken(sql.value(0).toString());
        accountId = sql.value(1).toUInt();
        model.setExpire(sql.value(2).toDateTime());
        if(sql.value(3).toBool())
            model.setMaster();

        model.setValid();
    }

    if(!model.token().isEmpty()) {
        lock.unlock();
        model.setAccount(findAccountById(accountId));
        lock.relock();
        if(!model.account().id()) // Session user not valid
            return Model::SessionModel();
    } else
        return Model::SessionModel();

    return model;
}

bool MySQLDriver::deleteSessionByToken(QString token)
{
    QMutexLocker lock(&m_mutex);

    QSqlQuery sql;
    sql.prepare(QString("DELETE FROM session ") +
                "WHERE `token` = :token;");

    sql.bindValue(":token", token);
    if(!sql.exec()) {
        m_lastError = sql.lastError().text();
        return false;
    }

    return true;
}

bool MySQLDriver::updateSession(QString token)
{
    QMutexLocker lock(&m_mutex);

    quint32 sessionTimeout = CORE->config().get("frontend")
            .findChildByKey("sessionTimeout")->value().toInt();

    QSqlQuery sql;
    sql.prepare(QString("UPDATE session SET expire = ") +
                        "DATE_ADD(NOW(), INTERVAL :expire second) " +
                        "WHERE token = :token;");

    sql.bindValue(":token", token);
    sql.bindValue(":expire", sessionTimeout);

    if(!sql.exec()) {
        m_lastError = sql.lastError().text();
        return false;
    }

    return true;
}

QList<Model::RoleModel> MySQLDriver::findAllRoles()
{
    QMutexLocker lock(&m_mutex);
    QList<Model::RoleModel> result;

    QSqlQuery sql;
    sql.prepare(QString("SELECT id,") +
                "name," +
                "text," +
                "child " +
                "FROM role;");

    if(!sql.exec()) {
        m_lastError = sql.lastError().text();
        return result;
    }

    while(sql.next()) {
        Model::RoleModel model;
        model.setId(sql.value(0).toUInt());
        model.setName(sql.value(1).toString());
        model.setText(sql.value(2).toString());
        model.setChild(sql.value(3).toUInt());

        result << model;
    }

    return result;
}

Model::RoleModel MySQLDriver::findRoleById(quint8 id)
{
    QMutexLocker lock(&m_mutex);
    Model::RoleModel model;

    QSqlQuery sql;
    sql.prepare(QString("SELECT id,") +
                "name," +
                "text," +
                "child " +
                "FROM role WHERE id = :id LIMIT 1;");

    sql.bindValue(":id", id);

    if(!sql.exec()) {
        m_lastError = sql.lastError().text();
        qDebug() << m_lastError;
        return model;
    }

    while(sql.next()) {
        model.setId(sql.value(0).toUInt());
        model.setName(sql.value(1).toString());
        model.setText(sql.value(2).toString());
        model.setChild(sql.value(3).toUInt());
    }

    return model;
}

QList<Model::ProgramModel> MySQLDriver::findAllPrograms()
{
    QMutexLocker lock(&m_mutex);
    QList<Model::ProgramModel> result;

    QSqlQuery sql;
    sql.prepare(QString("SELECT id,") +
                "name," +
                "text," +
                "account," +
                "module," +
                "created," +
                "modified,"+
                "version,"+
                "autoload "
                "FROM program WHERE module = 0 ORDER BY name;");

    if(!sql.exec()) {
        m_lastError = sql.lastError().text();
        qDebug() << m_lastError;
        return result;
    }

    while(sql.next()) {
        Model::ProgramModel model;
        model.setId(sql.value(0).toUInt());
        model.setName(sql.value(1).toString());
        model.setText(sql.value(2).toString());
        model.setProgram();
        model.setCreated(sql.value(5).toDateTime());
        model.setModified(sql.value(6).toDateTime());
        model.setVersion(sql.value(7).toUInt());
        model.setAutoload(sql.value(8).toBool());

        lock.unlock();
        model.setAccount(findAccountById(sql.value(3).toUInt()));
        lock.relock();

        result << model;
    }

    return result;
}

QList<Model::ProgramModel> MySQLDriver::findAllModules()
{
    QMutexLocker lock(&m_mutex);
    QList<Model::ProgramModel> result;

    QSqlQuery sql;
    sql.prepare(QString("SELECT id,") +
                "name," +
                "text," +
                "account," +
                "module," +
                "created," +
                "modified,"+
                "version "+
                "FROM program WHERE module = 1 ORDER BY name;");

    if(!sql.exec()) {
        m_lastError = sql.lastError().text();
        qDebug() << m_lastError;
        return result;
    }

    while(sql.next()) {
        Model::ProgramModel model;
        model.setId(sql.value(0).toUInt());
        model.setName(sql.value(1).toString());
        model.setText(sql.value(2).toString());
        model.setModule();
        model.setCreated(sql.value(5).toDateTime());
        model.setModified(sql.value(6).toDateTime());
        model.setVersion(sql.value(7).toUInt());

        lock.unlock();
        model.setAccount(findAccountById(sql.value(3).toUInt()));
        lock.relock();

        result << model;
    }

    return result;
}

bool MySQLDriver::deleteProgram(Model::ProgramModel &program)
{
    QMutexLocker lock(&m_mutex);
    Model::ProgramModel model;

    QSqlQuery sql;
    sql.prepare(QString("DELETE FROM program ") +
                "WHERE `id` = :id;");

    sql.bindValue(":id", program.id());
    if(!sql.exec()) {
        model.setLastError(sql.lastError().text());
        return false;
    }

    program = Model::ProgramModel();
    return true;
}

bool MySQLDriver::saveProgram(Model::ProgramModel &program)
{
    // Check if account exists
    if(!program.name().isEmpty()) {
        Model::ProgramModel model;
        if(program.isModule())
            model = findModuleByName(program.name());
       else
            model = findProgramByName(program.name());
        if(model.lastError().length()) {
            m_lastError = model.lastError();
            return false;
        }

        if(!model.id()) {
            program.setLastError("Program not found " + program.name());
            return false;
        }
    } else {
        program.setLastError("No program name set.");
        return false;
    }

    // If program exist, persist data
    QMutexLocker lock(&m_mutex);
    QSqlQuery sql;
    QString sqlString = QString("UPDATE program SET autoload = 0,") +
                                "text = :text," +
                                "version = :version WHERE id = :id";


    sql.prepare(sqlString);

    sql.bindValue(":text",      program.text());
    sql.bindValue(":id",        program.id());
    sql.bindValue(":version",   program.version());

    if(!sql.exec()) {
        m_lastError = sql.lastError().text();
        qDebug() << m_lastError;
        return false;
    }

    if(program.autoload()) {
        lock.unlock();
        autoloadProgram(program);
        lock.relock();
    }

    return true;
}

bool MySQLDriver::addProgram(Model::ProgramModel &program)
{
    bool exists = true;

    // Check if account exists
    if(!program.name().isEmpty()) {
        Model::ProgramModel model;
        if(program.isModule())
            model = findModuleByName(program.name());
        else
            model = findProgramByName(program.name());
        if(model.lastError().length()) {
            m_lastError = model.lastError();
            return false;
        }

        if(model.id()) {
            program.setLastError("Program already exists " + program.name());
            return false;
        }

        exists = (bool)program.id();
    } else {
        program.setLastError("No program name set.");
        return false;
    }

    if(exists) {
        program.setLastError("Program already exists " + program.name());
        return false;
    }

    // If account not exist, persist data
    QMutexLocker lock(&m_mutex);
    QSqlQuery sql;
    QString sqlString = QString("INSERT INTO program (code, name, text, account,"
                                "module, version, autoload) VALUES(") +
            "'// Type code here ...'," +
            ":name," +
            ":text," +
            ":account," +
            ":module," +
            ":version," +
            ":autoload"
            ");";


    sql.prepare(sqlString);

    sql.bindValue(":name",      program.name());
    sql.bindValue(":text",      program.text());
    sql.bindValue(":account",   program.account().id());
    sql.bindValue(":module",    program.isModule());
    sql.bindValue(":version",   program.version());

    if(!sql.exec()) {
        m_lastError = sql.lastError().text();
        qDebug() << m_lastError;
        return false;
    }

    if(program.autoload()) {
        lock.unlock();
        program = findProgramByName(program.name());
        autoloadProgram(program);
        lock.relock();
    }

    return true;
}

Model::ProgramModel MySQLDriver::findProgramByName(QString name)
{
    QMutexLocker lock(&m_mutex);
    Model::ProgramModel model;

    QSqlQuery sql;
    sql.prepare(QString("SELECT id,") +
                "name," +
                "text," +
                "account," +
                "module," +
                "version," +
                "created,"+
                "modified,"+
                "autoload "
                "FROM program " +
                "WHERE `name` = :name AND `module` = 0;");

    sql.bindValue(":name", name);
    if(!sql.exec()) {
        model.setLastError(sql.lastError().text());
        m_lastError = sql.lastError().text();
        return model;
    }

    while(sql.next()) {
        model.setId(sql.value(0).toUInt());
        model.setName(sql.value(1).toString());
        model.setText(sql.value(2).toString());

        if(sql.value(4).toBool())
            model.setModule();
        else
            model.setProgram();

        model.setVersion(sql.value(5).toUInt());
        model.setCreated(sql.value(6).toDateTime());
        model.setModified(sql.value(7).toDateTime());
        model.setAutoload(sql.value(8).toUInt());

        lock.unlock();
        model.setAccount(findAccountById(sql.value(3).toUInt()));
        lock.relock();
    }

    return model;
}

Model::ProgramModel MySQLDriver::findModuleByName(QString name)
{
    QMutexLocker lock(&m_mutex);
    Model::ProgramModel model;

    QSqlQuery sql;
    sql.prepare(QString("SELECT id,") +
                "name," +
                "text," +
                "account," +
                "module," +
                "version," +
                "created,"+
                "modified "+
                "FROM program " +
                "WHERE `name` = :name AND `module` = 1;");

    sql.bindValue(":name", name);
    if(!sql.exec()) {
        model.setLastError(sql.lastError().text());
        m_lastError = sql.lastError().text();
        return model;
    }

    while(sql.next()) {
        model.setId(sql.value(0).toUInt());
        model.setName(sql.value(1).toString());
        model.setText(sql.value(2).toString());

        if(sql.value(4).toBool())
            model.setModule();
        else
            model.setProgram();

        model.setVersion(sql.value(5).toUInt());
        model.setCreated(sql.value(6).toDateTime());
        model.setModified(sql.value(7).toDateTime());

        lock.unlock();
        model.setAccount(findAccountById(sql.value(3).toUInt()));
        lock.relock();
    }

    return model;
}

QList<Model::LogModel> MySQLDriver::getLogsByFilter(Model::FilterModel filter)
{
    QMutexLocker lock(&m_mutex);
    QList<Model::LogModel> result;
    QList<QString> conditions;
    QString strFilter;

    if(filter.account().id()) {
        conditions.append(QString("account = ") + QString::number(filter.account().id()));
    }

    if(filter.priority() >= 0) {
        conditions.append(QString("priority >= ") + QString::number(filter.priority()));
    }

    if(filter.created().isValid()) {
        conditions.append(QString("created >= :created"));
    }

    if(filter.text().length()) {
        conditions.append("text LIKE :text");
    }

    if(conditions.count()) {
        strFilter = "WHERE ";
        foreach(auto condition, conditions) {
            strFilter += condition + " AND ";
        }
        strFilter.truncate(strFilter.length()-4);
    }

    QString limit;
    if(filter.limit() >= 99 || filter.limit() <= 0) {
        limit = "LIMIT 99";
    } else
        limit = "LIMIT " + QString::number(filter.limit());

    QSqlQuery sql;
    sql.prepare(QString("SELECT id,") +
                "priority," +
                "created," +
                "text," +
                "account " +
                "FROM log " + strFilter + " ORDER BY created DESC "+limit+";");

    if(filter.text().length()) {
        sql.bindValue(":text", "%"+filter.text()+"%");
    }

    if(filter.created().isValid()) {
        sql.bindValue(":created", filter.created().toString("yyyy-MM-dd hh:mm:ss"));
    }

    if(!sql.exec()) {
        m_lastError = sql.lastError().text();
        qDebug() << m_lastError;
        return result;
    }

    while(sql.next()) {
        Model::LogModel model;
        model.setId(sql.value(0).toUInt());
        model.setPriority(sql.value(1).toUInt());
        model.setCreated(sql.value(2).toDateTime());
        model.setText(sql.value(3).toString());


        lock.unlock();
        model.setAccount(findAccountById(sql.value(4).toUInt()));
        lock.relock();

        result << model;
    }

    return result;
}

bool MySQLDriver::addLog(Model::LogModel &log)
{
    QMutexLocker lock(&m_mutex);
    QSqlQuery sql;
    QString sqlString = QString("INSERT INTO log (priority, text, account) "
                                "VALUES (") +
            ":priority," +
            ":text," +
            ":account" +
            ");";


    sql.prepare(sqlString);

    sql.bindValue(":priority",  log.priority());
    sql.bindValue(":text",      log.text());
    sql.bindValue(":account",   log.account().id());

    if(!sql.exec()) {
        m_lastError = sql.lastError().text();
        return false;
    }

    return true;
}

bool MySQLDriver::clearLog()
{
    QMutexLocker lock(&m_mutex);

    QSqlQuery sql;
    sql.prepare(QString("TRUNCATE log;"));
    sql.exec();

    if(!sql.exec()) {
        m_lastError = sql.lastError().text();
        return false;
    }

    return true;
}

Model::SessionModel MySQLDriver::findValidSlaveSession()
{
    QMutexLocker lock(&m_mutex);
    Model::SessionModel model;

    QSqlQuery sql;
    sql.prepare(QString("SELECT token, account, expire, master FROM session ") +
                        "WHERE master = 0 AND expire >= NOW() " +
                        "ORDER BY created LIMIT 1;");

    if(!sql.exec()) {
        m_lastError = sql.lastError().text();
        return model;
    }

    quint32 accountId = 0;
    while(sql.next()) {
        model.setToken(sql.value(0).toString());
        accountId = sql.value(1).toUInt();
        model.setExpire(sql.value(2).toDateTime());
        if(sql.value(3).toBool())
            model.setMaster();

        model.setValid();
    }

    if(!model.token().isEmpty()) {
        lock.unlock();
        model.setAccount(findAccountById(accountId));
        lock.relock();
        if(!model.account().id()) // Session user not valid
            return Model::SessionModel();
    } else
        return Model::SessionModel();

    return model;
}

bool MySQLDriver::slaveSessionToMaster(QString token)
{
    QMutexLocker lock(&m_mutex);
    QSqlQuery sql;
    sql.prepare(QString("UPDATE session SET master = 1 ") +
                        "WHERE token = :token;");

    sql.bindValue(":token", token);

    if(!sql.exec()) {
        m_lastError = sql.lastError().text();
        return false;
    }

    return true;
}

bool MySQLDriver::masterSessionToSlave(QString token)
{
    QMutexLocker lock(&m_mutex);
    QSqlQuery sql;
    sql.prepare(QString("UPDATE session SET master = 0 ") +
                        "WHERE token = :token;");

    sql.bindValue(":token", token);

    if(!sql.exec()) {
        m_lastError = sql.lastError().text();
        return false;
    }

    return true;
}

QString MySQLDriver::getProgramCodeById(quint32 id)
{
    QMutexLocker lock(&m_mutex);
    Model::ProgramModel model;

    QSqlQuery sql;
    sql.prepare(QString("SELECT id, code ") +
                "FROM program " +
                "WHERE `id` = :id;");

    sql.bindValue(":id", id);
    if(!sql.exec()) {
        model.setLastError(sql.lastError().text());
        m_lastError = sql.lastError().text();
        return "";
    }

    while(sql.next()) {
        return sql.value(1).toString();
    }

    return QString();
}

bool MySQLDriver::autoloadProgram(Model::ProgramModel program)
{
    QMutexLocker lock(&m_mutex);
    QSqlQuery sql;
    QString sqlString = QString("UPDATE program SET ") +
                                "autoload = 0";

    sql.prepare(sqlString);

    if(!sql.exec()) {
        m_lastError = sql.lastError().text();
        qDebug() << m_lastError;
        return false;
    }


    sqlString = QString("UPDATE program SET ") +
                                "autoload = 1 " +
                                "WHERE id = :id";


    sql.prepare(sqlString);
    sql.bindValue(":id",        program.id());

    if(!sql.exec()) {
        m_lastError = sql.lastError().text();
        qDebug() << m_lastError;
        return false;
    }

    return true;
}

Model::ProgramModel MySQLDriver::findAutoloadProgram()
{
    QMutexLocker lock(&m_mutex);
    Model::ProgramModel model;

    QSqlQuery sql;
    sql.prepare(QString("SELECT id,") +
                "name," +
                "text," +
                "account," +
                "module," +
                "version," +
                "created,"+
                "modified,"+
                "autoload "
                "FROM program " +
                "WHERE `autoload`;");

    if(!sql.exec()) {
        model.setLastError(sql.lastError().text());
        m_lastError = sql.lastError().text();
        return model;
    }

    while(sql.next()) {
        model.setId(sql.value(0).toUInt());
        model.setName(sql.value(1).toString());
        model.setText(sql.value(2).toString());

        if(sql.value(4).toBool())
            model.setModule();
        else
            model.setProgram();

        model.setVersion(sql.value(5).toUInt());
        model.setCreated(sql.value(6).toDateTime());
        model.setModified(sql.value(7).toDateTime());
        model.setAutoload(sql.value(8).toUInt());

        lock.unlock();
        model.setAccount(findAccountById(sql.value(3).toUInt()));
        lock.relock();
    }

    return model;
}

bool MySQLDriver::setProgramCodeById(Model::ProgramModel program)
{
    // Check if account exists
    if(!program.name().isEmpty()) {
        Model::ProgramModel model;
        if(program.isModule())
            model = findModuleByName(program.name());
       else
            model = findProgramByName(program.name());
        if(model.lastError().length()) {
            m_lastError = model.lastError();
            return false;
        }

        if(!model.id()) {
            program.setLastError("Program not found " + program.name());
            return false;
        }
    } else {
        program.setLastError("No program name set.");
        return false;
    }

    // If program exist, persist data
    QMutexLocker lock(&m_mutex);
    QSqlQuery sql;
    QString sqlString = QString("UPDATE program SET ") +
                                "code = :code " +
                                "WHERE id = :id";


    sql.prepare(sqlString);

    sql.bindValue(":code",      program.code());
    sql.bindValue(":id",        program.id());

    if(!sql.exec()) {
        m_lastError = sql.lastError().text();
        qDebug() << m_lastError;
        return false;
    }

    if(program.autoload()) {
        lock.unlock();
        autoloadProgram(program);
        lock.relock();
    }

    return true;
}

QString MySQLDriver::getModuleCodeByName(QString moduleName)
{
    QMutexLocker lock(&m_mutex);
    Model::ProgramModel model;

    QSqlQuery sql;
    sql.prepare(QString("SELECT code ") +
                "FROM program " +
                "WHERE `name` = :name AND `module`;");

    sql.bindValue(":name", moduleName);
    if(!sql.exec()) {
        model.setLastError(sql.lastError().text());
        m_lastError = sql.lastError().text();
        return "";
    }

    while(sql.next()) {
        return sql.value(0).toString();
    }

    return QString();
}

Model::ReportModel MySQLDriver::createReport(Model::ReportModel &report)
{
    QMutexLocker lock(&m_mutex);

    QSqlQuery sql;
    sql.prepare(QString("INSERT INTO report (title, description, serial, account, template, params) ") +
                        "VALUES (:title, :desc, :serial, :account, :template, :params);");

    if(report.tpl().isEmpty())
        report.setTpl("default");

    sql.bindValue(":title",     report.title());
    sql.bindValue(":desc",      report.description());
    sql.bindValue(":serial",    report.serial());
    sql.bindValue(":account",   report.account().id());
    sql.bindValue(":template",  report.tpl());
    sql.bindValue(":params",    report.paramsStr());

    if(!sql.exec()) {
        m_lastError = sql.lastError().text();
        return Model::ReportModel();
    }

    int reportId = sql.lastInsertId().toUInt();
    lock.unlock();
    report = findReportById(reportId);
    lock.relock();
    if(!report.id()) // Error ocured ...
        return Model::ReportModel();

    return report;
}

bool MySQLDriver::finishReport(Model::ReportModel &report)
{
    QSqlQuery sql;
    report.setResult(2);

    /// Get all tests here and check if they all are success.
    /// Then set result to 1 (fail) or 2 (pass)
    QList<Model::TestModel> tests = findTestsByReport(report);
    foreach(auto test, tests) {
        if((test.result() < test.min() || test.result() > test.max()) || test.result().isNull()) {
            report.setResult(1);
            break;
        }
    }

    QMutexLocker lock(&m_mutex);

    sql.prepare(QString("UPDATE report SET finished = NOW(), locked = 1, result = :result ") +
                "WHERE `id` = :id;");

    sql.bindValue(":id", report.id());
    sql.bindValue(":result", report.result());
    if(!sql.exec()) {
        m_lastError = sql.lastError().text();
        return false;
    }

    return true;
}

Model::TestModel MySQLDriver::createTest(Model::TestModel &test)
{
    QMutexLocker lock(&m_mutex);

    QSqlQuery sql;
    sql.prepare(QString("INSERT INTO test (report, title, description, unit, min, max, expected) ") +
                        "VALUES (:report, :title, :desc, :unit, :min, :max, :expected);");

    sql.bindValue(":report",    test.report().id());
    sql.bindValue(":title",     test.title());
    sql.bindValue(":desc",      test.description());
    sql.bindValue(":unit",      test.unit());
    sql.bindValue(":min",       test.min());
    sql.bindValue(":max",       test.max());
    sql.bindValue(":expected",  test.expected());

    if(!sql.exec()) {
        m_lastError = sql.lastError().text();
        return Model::TestModel();
    }

    int testId = sql.lastInsertId().toUInt();
    lock.unlock();
    test = findTestById(testId);
    lock.relock();
    if(!test.id()) // Error ocured ...
        return Model::TestModel();

    return test;
}

bool MySQLDriver::finishTest(Model::TestModel &test)
{
    QMutexLocker lock(&m_mutex);

    QSqlQuery sql;
    sql.prepare(QString("UPDATE test SET finished = NOW(), result = :result ") +
                "WHERE `id` = :id;");

    sql.bindValue(":id", test.id());
    sql.bindValue(":result", test.result());

    if(!sql.exec()) {
        m_lastError = sql.lastError().text();
        qDebug() << "MYSQL FINISH TEST: " + m_lastError;
        return false;
    }

    return true;
}

QList<Model::ReportModel> MySQLDriver::getReportsByFilter(Model::FilterModel filter)
{
    QMutexLocker lock(&m_mutex);
    QList<Model::ReportModel> result;
    QList<QString> conditions;
    QString strFilter;

    if(filter.account().id()) {
        conditions.append(QString("account = ") + QString::number(filter.account().id()));
    }

    if(filter.priority() >= 0) {
        conditions.append(QString("result = ") + QString::number(filter.priority()));
    }

    if(filter.created().isValid()) {
        conditions.append(QString("created >= :created"));
    }

    if(filter.text().length()) {
        conditions.append("title LIKE :text OR serial LIKE :text OR account LIKE :text");
    }

    if(conditions.count()) {
        strFilter = "WHERE ";
        foreach(auto condition, conditions) {
            strFilter += condition + " AND ";
        }
        strFilter.truncate(strFilter.length()-4);
    }

    QString limit;
    if(filter.limit() >= 99 || filter.limit() <= 0) {
        limit = "LIMIT 99";
    } else
        limit = "LIMIT " + QString::number(filter.limit());

    QSqlQuery sql;
    sql.prepare(QString("SELECT id,") +
                "title," +
                "description," +
                "created," +
                "finished, " +
                "account, " +
                "locked, " +
                "serial, " +
                "result, " +
                "template, " +
                "params "
                "FROM report " + strFilter + " ORDER BY created DESC "+limit+";");

    if(filter.text().length()) {
        sql.bindValue(":text", "%"+filter.text()+"%");
    }

    if(filter.created().isValid()) {
        sql.bindValue(":created", filter.created().toString("yyyy-MM-dd hh:mm:ss"));
    }

    if(!sql.exec()) {
        m_lastError = sql.lastError().text();
        qDebug() << m_lastError;
        return result;
    }

    while(sql.next()) {
        Model::ReportModel model;
        model.setId(sql.value(0).toUInt());
        model.setTitle(sql.value(1).toString());
        model.setDescription(sql.value(2).toString());
        model.setCreated(sql.value(3).toDateTime());
        model.setFinished(sql.value(4).toDateTime());
        if(sql.value(6).toBool()) model.lock();
        model.setSerial(sql.value(7).toString());
        model.setResult(sql.value(8).toUInt());
        model.setTpl(sql.value(9).toString());
        model.setParamsStr(sql.value(10).toString());

        lock.unlock();
        model.setAccount(findAccountById(sql.value(5).toUInt()));
        lock.relock();

        result << model;
    }

    return result;
}

bool MySQLDriver::deleteReport(Model::ReportModel &model)
{
    QMutexLocker lock(&m_mutex);

    QSqlQuery sql;
    sql.prepare(QString("DELETE FROM report ") +
                "WHERE `id` = :id;");

    sql.bindValue(":id", model.id());
    if(!sql.exec()) {
        model.setLastError(sql.lastError().text());
        return false;
    }

    sql.prepare(QString("DELETE FROM test ") +
                "WHERE `report` = :report;");

    sql.bindValue(":report", model.id());
    if(!sql.exec()) {
        model.setLastError(sql.lastError().text());
        return false;
    }

    model = Model::ReportModel();
    return true;
}

Model::ReportModel MySQLDriver::findReportById(quint32 reportId)
{
    QMutexLocker lock(&m_mutex);
    Model::ReportModel model;

    QSqlQuery sql;
    sql.prepare(QString("SELECT id,") +
                "title," +
                "description," +
                "created," +
                "finished," +
                "account," +
                "locked,"+
                "serial,"+
                "result, "+
                "template, " +
                "params " +
                "FROM report " +
                "WHERE `id` = :id;");

    sql.bindValue(":id", reportId);
    if(!sql.exec()) {
        model.setLastError(sql.lastError().text());
        return model;
    }

    while(sql.next()) {
        model.setId(sql.value(0).toUInt());
        model.setTitle(sql.value(1).toString());
        model.setDescription(sql.value(2).toString());
        model.setCreated(sql.value(3).toDateTime());
        model.setFinished(sql.value(4).toDateTime());
        if(sql.value(6).toBool()) model.lock();
        model.setSerial(sql.value(7).toString());
        model.setResult(sql.value(8).toBool());
        model.setTpl(sql.value(9).toString());
        model.setParamsStr(sql.value(10).toString());

        lock.unlock();
        model.setAccount(findAccountById(sql.value(5).toUInt()));
        lock.relock();
    }

    return model;
}

Model::TestModel MySQLDriver::findTestById(quint32 testId)
{
    QMutexLocker lock(&m_mutex);
    Model::TestModel model;

    QSqlQuery sql;
    QString query = QString("SELECT id,") +
            "report," +
            "title," +
            "description," +
            "unit," +
            "min," +
            "max,"+
            "result,"+
            "created, "+
            "finished "
            "FROM test " +
            "WHERE `id` = " + QString::number(testId) + ";";

    if(!sql.exec(query)) {
        model.setLastError(sql.lastError().text());
        return model;
    }

    while(sql.next()) {
        model.setId(sql.value(0).toUInt());
        model.setTitle(sql.value(2).toString());
        model.setDescription(sql.value(3).toString());
        model.setUnit(sql.value(4).toString());
        model.setMin(sql.value(5).toDouble());
        model.setMax(sql.value(6).toDouble());
        model.setResult(sql.value(7));
        model.setCreated(sql.value(8).toDateTime());
        model.setFinished(sql.value(9).toDateTime());

        lock.unlock();
        model.setReport(findReportById(sql.value(1).toUInt()));
        lock.relock();
    }

    return model;
}

QList<Model::TestModel> MySQLDriver::findTestsByReport(Model::ReportModel report)
{
    QMutexLocker lock(&m_mutex);
    QList<Model::TestModel> models;

    QSqlQuery sql;
    QString query = QString("SELECT id,") +
                "report," +
                "title," +
                "description," +
                "unit," +
                "min," +
                "max,"+
                "result,"+
                "created, "+
                "finished, "+
                "expected "
                "FROM test " +
                "WHERE `report` = " + QString::number(report.id()) + ";";

    if(!sql.exec(query)) {
        m_lastError = sql.lastError().text();
        return models;
    }

    while(sql.next()) {
        Model::TestModel model;
        model.setId(sql.value(0).toUInt());
        model.setTitle(sql.value(2).toString());
        model.setDescription(sql.value(3).toString());
        model.setUnit(sql.value(4).toString());
        model.setMin(sql.value(5).toDouble());
        model.setMax(sql.value(6).toDouble());
        model.setResult(sql.value(7));
        model.setCreated(sql.value(8).toDateTime());
        model.setFinished(sql.value(9).toDateTime());
        model.setExpected(sql.value(10).toDouble());
        model.setReport(report);

        models << model;
    }

    return models;
}

QList<Model::InterfaceModel> MySQLDriver::findAllInterfaces()
{
    QMutexLocker lock(&m_mutex);
    QList<Model::InterfaceModel> result;

    QSqlQuery sql;
    sql.prepare(QString("SELECT id,") +
                "title," +
                "version," +
                "account," +
                "created," +
                "modified "+
                "FROM interface WHERE visible ORDER BY title;");

    if(!sql.exec()) {
        m_lastError = sql.lastError().text();
        return result;
    }

    while(sql.next()) {
        Model::InterfaceModel model;
        model.setId(sql.value(0).toUInt());
        model.setTitle(sql.value(1).toString());
        model.setVersion(sql.value(2).toString());
        model.setCreated(sql.value(4).toDateTime());
        model.setModified(sql.value(5).toDateTime());

        lock.unlock();
        model.setAccount(findAccountById(sql.value(3).toUInt()));
        lock.relock();

        result << model;
    }

    return result;
}

Model::InterfaceModel MySQLDriver::findInterfaceByName(QString name)
{
    QMutexLocker lock(&m_mutex);
    Model::InterfaceModel model;

    QSqlQuery sql;
    sql.prepare(QString("SELECT id, ") +
                "title, " +
                "version, " +
                "account, " +
                "created, "+
                "modified "+
                "FROM interface " +
                "WHERE title = :title;");

    sql.bindValue(":title", name);
    if(!sql.exec()) {
        model.setLastError(sql.lastError().text());
        m_lastError = sql.lastError().text();
        return model;
    }

    while(sql.next()) {
        model.setId(sql.value(0).toUInt());
        model.setTitle(sql.value(1).toString());
        model.setVersion(sql.value(2).toString());
        model.setCreated(sql.value(4).toDateTime());
        model.setModified(sql.value(5).toDateTime());

        lock.unlock();
        model.setAccount(findAccountById(sql.value(3).toUInt()));
        lock.relock();
    }

    return model;
}

bool MySQLDriver::deleteInterface(Model::InterfaceModel &iface)
{
    QMutexLocker lock(&m_mutex);

    QSqlQuery sql;
    sql.prepare(QString("DELETE FROM interface ") +
                "WHERE `id` = :id;");

    sql.bindValue(":id", iface.id());
    if(!sql.exec()) {
        m_lastError = sql.lastError().text();
        return false;
    }

    iface = Model::InterfaceModel();
    return true;
}

bool MySQLDriver::addInterface(Model::InterfaceModel &iface)
{
    // Check if account exists
    if(!iface.title().isEmpty()) {
        Model::InterfaceModel model = findInterfaceByName(iface.title());
        if(model.lastError().length()) {
            return false;
        }

        if(model.id()) {
            iface.setLastError("Interface already exists " + iface.title());
            return false;
        }
    } else {
        iface.setLastError("No interface title set.");
        return false;
    }

    // If account not exist, persist data
    QMutexLocker lock(&m_mutex);
    QSqlQuery sql;
    QString sqlString = QString("INSERT INTO interface (title, version, code, account) VALUES (") +
            ":title, " +
            ":version, " +
            ":code, " +
            ":account" +
            ");";


    sql.prepare(sqlString);

    sql.bindValue(":title",     iface.title());
    sql.bindValue(":version",   iface.version());
    sql.bindValue(":account",   iface.account().id());
    sql.bindValue(":code",      "Type code here ...");

    if(!sql.exec()) {
        m_lastError = sql.lastError().text();
        return false;
    }

    return true;
}

bool MySQLDriver::saveInterface(Model::InterfaceModel &iface)
{
    // Check if account exists
    if(!iface.title().isEmpty()) {
        Model::InterfaceModel model = findInterfaceByName(iface.title());

        if(!model.id()) {
            iface.setLastError("Interface not found " + iface.title());
            return false;
        }
    } else {
        iface.setLastError("No interface name set.");
        return false;
    }

    // If program exist, persist data
    QMutexLocker lock(&m_mutex);
    QSqlQuery sql;
    QString sqlString = QString("UPDATE interface SET ") +
                                "version = :version WHERE id = :id";


    sql.prepare(sqlString);

    sql.bindValue(":id",        iface.id());
    sql.bindValue(":version",   iface.version());

    if(!sql.exec()) {
        m_lastError = sql.lastError().text();
        return false;
    }

    return true;
}

QString MySQLDriver::getInterfaceCodeById(quint32 id)
{
    QMutexLocker lock(&m_mutex);

    QSqlQuery sql;
    sql.prepare(QString("SELECT id, code ") +
                "FROM interface " +
                "WHERE `id` = :id;");

    sql.bindValue(":id", id);
    if(!sql.exec()) {
        m_lastError = sql.lastError().text();
        return "";
    }

    while(sql.next()) {
        return sql.value(1).toString().toLatin1();
    }

    return QString();
}

bool MySQLDriver::setInterfaceCodeById(Model::InterfaceModel iface)
{

    // Check if account exists
    if(!iface.title().isEmpty()) {
        Model::InterfaceModel model = findInterfaceByName(iface.title());

        if(!model.id()) {
            iface.setLastError("Interface not found " + iface.title());
            return false;
        }
    } else {
        iface.setLastError("No interface title set.");
        return false;
    }

    // If program exist, persist data
    QMutexLocker lock(&m_mutex);
    QSqlQuery sql;
    QString sqlString = QString("UPDATE interface SET ") +
                                "code = :code " +
                                "WHERE id = :id";


    sql.prepare(sqlString);

    sql.bindValue(":code",      iface.code());
    sql.bindValue(":id",        iface.id());

    if(!sql.exec()) {
        m_lastError = sql.lastError().text();
        return false;
    }

    return true;
}


//////////////////////////////////////////////////////////////////////////////////////////////////
/// \brief MySQLDriver::findAllTemplates
/// \return
///////

QList<Model::TemplateModel> MySQLDriver::findAllTemplates()
{
    QMutexLocker lock(&m_mutex);
    QList<Model::TemplateModel> result;

    QSqlQuery sql;
    sql.prepare(QString("SELECT id,") +
                "name," +
                "version," +
                "account," +
                "created," +
                "modified "+
                "FROM template ORDER BY name;");

    if(!sql.exec()) {
        m_lastError = sql.lastError().text();
        return result;
    }

    while(sql.next()) {
        Model::TemplateModel model;
        model.setId(sql.value(0).toUInt());
        model.setName(sql.value(1).toString());
        model.setVersion(sql.value(2).toString());
        model.setCreated(sql.value(4).toDateTime());
        model.setModified(sql.value(5).toDateTime());

        lock.unlock();
        model.setAccount(findAccountById(sql.value(3).toUInt()));
        lock.relock();

        result << model;
    }

    return result;
}

Model::TemplateModel MySQLDriver::findTemplateByName(QString tplName)
{
    QMutexLocker lock(&m_mutex);
    Model::TemplateModel model;

    QSqlQuery sql;
    sql.prepare(QString("SELECT id, ") +
                "name, " +
                "version, " +
                "account, " +
                "created, "+
                "modified "+
                "FROM template " +
                "WHERE name = :name;");

    sql.bindValue(":name", tplName);
    if(!sql.exec()) {
        model.setLastError(sql.lastError().text());
        m_lastError = sql.lastError().text();
        return model;
    }

    while(sql.next()) {
        model.setId(sql.value(0).toUInt());
        model.setName(sql.value(1).toString());
        model.setVersion(sql.value(2).toString());
        model.setCreated(sql.value(4).toDateTime());
        model.setModified(sql.value(5).toDateTime());

        lock.unlock();
        model.setAccount(findAccountById(sql.value(3).toUInt()));
        lock.relock();
    }

    return model;
}

bool MySQLDriver::deleteTemplate(Model::TemplateModel &tpl)
{
    QMutexLocker lock(&m_mutex);

    QSqlQuery sql;
    sql.prepare(QString("DELETE FROM template ") +
                "WHERE `id` = :id;");

    sql.bindValue(":id", tpl.id());
    if(!sql.exec()) {
        m_lastError = sql.lastError().text();
        return false;
    }

    tpl = Model::TemplateModel();
    return true;
}

bool MySQLDriver::addTemplate(Model::TemplateModel &tpl)
{
    // Check if account exists
    if(!tpl.name().isEmpty()) {
        Model::TemplateModel model = findTemplateByName(tpl.name());
        if(model.lastError().length()) {
            return false;
        }

        if(model.id()) {
            tpl.setLastError("Template already exists " + tpl.name());
            return false;
        }
    } else {
        tpl.setLastError("No template title set.");
        return false;
    }

    // If account not exist, persist data
    QMutexLocker lock(&m_mutex);
    QSqlQuery sql;
    QString sqlString = QString("INSERT INTO template (name, version, code, account) VALUES (") +
            ":name, " +
            ":version, " +
            ":code, " +
            ":account" +
            ");";


    sql.prepare(sqlString);

    sql.bindValue(":name",      tpl.name());
    sql.bindValue(":version",   tpl.version());
    sql.bindValue(":account",   tpl.account().id());
    sql.bindValue(":code",      "Type code here ...");

    if(!sql.exec()) {
        m_lastError = sql.lastError().text();
        return false;
    }

    return true;
}

bool MySQLDriver::saveTemplate(Model::TemplateModel &tpl)
{
    // Check if account exists
    if(!tpl.name().isEmpty()) {
        Model::TemplateModel model = findTemplateByName(tpl.name());

        if(!model.id()) {
            tpl.setLastError("Template not found " + tpl.name());
            return false;
        }
    } else {
        tpl.setLastError("No template name set.");
        return false;
    }

    // If program exist, persist data
    QMutexLocker lock(&m_mutex);
    QSqlQuery sql;
    QString sqlString = QString("UPDATE template SET ") +
                                "version = :version WHERE id = :id";


    sql.prepare(sqlString);

    sql.bindValue(":id",        tpl.id());
    sql.bindValue(":version",   tpl.version());

    if(!sql.exec()) {
        m_lastError = sql.lastError().text();
        return false;
    }

    return true;
}

QString MySQLDriver::getTemplateCodeById(quint32 id)
{
    QMutexLocker lock(&m_mutex);

    QSqlQuery sql;
    sql.prepare(QString("SELECT id, code ") +
                "FROM template " +
                "WHERE `id` = :id;");

    sql.bindValue(":id", id);
    if(!sql.exec()) {
        m_lastError = sql.lastError().text();
        return "";
    }

    while(sql.next()) {
        return sql.value(1).toString().toLatin1();
    }

    return QString();
}

bool MySQLDriver::setTemplateCodeById(Model::TemplateModel tpl)
{

    // Check if account exists
    if(!tpl.name().isEmpty()) {
        Model::TemplateModel model = findTemplateByName(tpl.name());

        if(!model.id()) {
            tpl.setLastError("Template not found " + tpl.name());
            return false;
        }
    } else {
        tpl.setLastError("No template title set.");
        return false;
    }

    // If program exist, persist data
    QMutexLocker lock(&m_mutex);
    QSqlQuery sql;
    QString sqlString = QString("UPDATE template SET ") +
                                "code = :code " +
                                "WHERE id = :id";


    sql.prepare(sqlString);

    sql.bindValue(":code",      tpl.code());
    sql.bindValue(":id",        tpl.id());

    if(!sql.exec()) {
        m_lastError = sql.lastError().text();
        return false;
    }

    return true;
}

} // namespace DataDriver
} // namespace DTF

