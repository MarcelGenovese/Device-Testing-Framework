#ifndef CORE_HPP
#define CORE_HPP

#include <QObject>
#include <QTranslator>
#include "Form/LoginForm.hpp"
#include "Form/SplashForm.hpp"
#include "Backend.hpp"
#include "MG/Qt/Settings.hpp"
#include "Model/HostModel.hpp"

namespace DTF
{

class Core : public QObject
{
  Q_OBJECT
public:
    explicit Core(QObject *parent = 0);
    ~Core();

    Form::LoginForm *frmLogin();
    Form::MainForm *frmMain();
    void setFrmMain(Form::MainForm *form);

    Backend *backend();

    QList<Model::HostModel> getHosts();
    void setHosts(QList<Model::HostModel> hosts);
    void addHost(Model::HostModel host);

    static Core *instance;
    void deleteHostByName(QString hostName);
    bool hostExists(QString hostName);

signals:

public slots:
    void bootstrap();

private:
  Form::LoginForm *m_frmLogin;
  Form::MainForm *m_frmMain;
  void setStyleDark();
  void setStyleLight();
  Form::SplashForm *m_frmSplash;
  QTranslator m_translator;

  Backend m_backend;
};

#define CORE DTF::Core::instance

} // Namespace DTF

#endif // CORE_HPP
