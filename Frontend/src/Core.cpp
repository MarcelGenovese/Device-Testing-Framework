#include "Core.hpp"

#include <QApplication>
#include <QStyleFactory>
#include <QFontDatabase>
#include <QSettings>
#include <QMessageBox>

namespace DTF
{


Core *Core::instance = 0;

Core::Core(QObject *parent) : QObject(parent), m_backend(this)
{
    instance = this;
}

Core::~Core()
{
    delete m_frmLogin;
}



void Core::bootstrap()
{
    // Show splashscreen
    //m_frmSplash   = new Form::SplashForm(QPixmap(":/img/splash.png"));
    //m_frmSplash->show(); /* Show splasscreen */

    // Set application font
    QFontDatabase::addApplicationFont(":/bin/Cantarell-Regular.ttf");
    QApplication::setFont(QFont("Cantarell-Regular", 10));

    // Set application constants
    QCoreApplication::setOrganizationName("MG");
    QCoreApplication::setOrganizationDomain("mgenovese.de");
    QCoreApplication::setApplicationVersion("1.0");
    QCoreApplication::setApplicationName("Device Testing Framework");

    QSettings settings;
    if(settings.value("style").toString() == "light")
        setStyleLight();
    else
        setStyleDark();

    // I18N
    QString lang = settings.value("lang").toString();
    if(!lang.isEmpty() && lang != "en_GB") {
        if (m_translator.load(lang, ":/i18n")) {
                qApp->installTranslator(&m_translator);
        } else {
            settings.setValue("lang", "en_GB");
            QMessageBox::warning(m_frmSplash, tr("Error loading language"),
                                 tr("Cannot load language") + " " +
                                 lang + ". " + tr("Falling back to en_GB."));
        }
    } else
        settings.setValue("lang", "en_GB");

    m_frmLogin = new Form::LoginForm();
    //m_frmSplash->finish(frmLogin());
    //m_frmSplash->deleteLater();
    m_frmLogin->show();
}

Form::LoginForm *Core::frmLogin()
{
    return m_frmLogin;
}

Form::MainForm *Core::frmMain()
{
    return m_frmMain;
}

void Core::setFrmMain(Form::MainForm *form)
{
    m_frmMain = form;
}

void Core::setStyleDark()
{
    QApplication::setStyle(QStyleFactory::create("Fusion"));
    QPalette palette;
    palette.setColor(QPalette::Window, QColor(53,53,53));
    palette.setColor(QPalette::WindowText, QColor(200,200,200));
    palette.setColor(QPalette::Base, QColor(53,53,53));
    palette.setColor(QPalette::AlternateBase, QColor(15,15,15));
    palette.setColor(QPalette::ToolTipBase, Qt::white);
    palette.setColor(QPalette::ToolTipText, Qt::white);
    palette.setColor(QPalette::Text, QColor(200,200,200));
    palette.setColor(QPalette::Button, QColor(53,53,53));
    palette.setColor(QPalette::ButtonText, QColor(200,200,200));
    palette.setColor(QPalette::BrightText, Qt::red);
    palette.setColor(QPalette::Disabled, QPalette::Text, QColor(100,100,100));
    palette.setColor(QPalette::Disabled, QPalette::ButtonText, QColor(100,100,100));
    palette.setColor(QPalette::Highlight, QColor(150,150,150).lighter());
    palette.setColor(QPalette::HighlightedText, Qt::black);

    qApp->setPalette(palette);
}

void Core::setStyleLight()
{
    QApplication::setStyle(QStyleFactory::create("Fusion"));
}

Backend *Core::backend()
{
    return &m_backend;
}

QList<Model::HostModel> Core::getHosts()
{
    QList<Model::HostModel> hosts;
    MG::Qt::Settings::loadObject("hosts", hosts);
    return hosts;
}

void Core::setHosts(QList<Model::HostModel> hosts)
{
    MG::Qt::Settings::saveObject("hosts", hosts);
}

void Core::addHost(Model::HostModel host)
{
    auto hosts = getHosts();
    hosts << host;
    setHosts(hosts);
}

void Core::deleteHostByName(QString hostName)
{
    QList<Model::HostModel> hosts;
    MG::Qt::Settings::loadObject("hosts", hosts);

    for(int i = 0; i < hosts.count(); i++) {
        if(hosts[i].name() == hostName) {
            hosts.removeAt(i);
            break;
        }
    }

    setHosts(hosts);
}

bool Core::hostExists(QString hostName)
{
    auto hosts = getHosts();
    for(int i = 0; i < hosts.count(); i++) {
        if(hosts[i].name() == hostName) {
            hosts.removeAt(i);
            return true;
        }
    }

    return false;
}


} // Namespace DTF

