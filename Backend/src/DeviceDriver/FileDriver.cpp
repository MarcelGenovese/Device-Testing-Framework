#include "FileDriver.hpp"
#include "../Core.hpp"

namespace DTF {
namespace DeviceDriver {

FileDriver::FileDriver(ConfigChild config, QObject *parent) : QObject(parent)
{
    m_path = config["path"].value().toString();
}

QScriptValue FileDriver::remove(QString fileName)
{
    filter(fileName);
    return QFile::remove(m_path + "/" + fileName);
}

QScriptValue FileDriver::copy(QString sourceFile, QString destinationFile)
{
    filter(sourceFile);
    filter(destinationFile);
    return QFile::copy(m_path + "/" + sourceFile, m_path + "/" + destinationFile);
}

QScriptValue FileDriver::rename(QString sourceFile, QString destinationFile)
{
    filter(sourceFile);
    filter(destinationFile);
    return QFile::rename(m_path + "/" + sourceFile, m_path + "/" + destinationFile);
}

QScriptValue FileDriver::exists(QString fileName)
{
    filter(fileName);
    return QFile::exists(m_path + "/" + fileName);
}

QScriptValue FileDriver::listFiles(QString path)
{
    filter(path);
    QDir dir(m_path + "/" + path);
    QStringList result = dir.entryList(QDir::NoDotAndDotDot | QDir::Files | QDir::Hidden);
    return qScriptValueFromSequence(CORE->script().engine(), result);
}

QScriptValue FileDriver::listDirs(QString path)
{
    filter(path);
    QDir dir(m_path + "/" + path);
    QStringList result = dir.entryList(QDir::NoDotAndDotDot | QDir::AllDirs | QDir::Hidden);
    return qScriptValueFromSequence(CORE->script().engine(), result);
}

ConfigChild &FileDriver::getConfig()
{
    return m_config;
}

QObject *FileDriver::getQObject()
{
    return this;
}

void FileDriver::mainLoop()
{
    QMutexLocker lock(&m_lock);
    QThread::sleep(1);
}

QString FileDriver::lastError()
{
    return m_lastError;
}

void FileDriver::filter(QString &fileName)
{
    fileName.remove(QRegExp("(\\.\\.)"));
    fileName.replace(QRegExp("(//)"), "/");
}

} // namespace DeviceDriver
} // namespace DTF
