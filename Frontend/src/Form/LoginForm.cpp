#include "LoginForm.hpp"
#include "ui_LoginForm.h"

#ifdef QT_DEBUG
#include <QDebug>
#endif
#include <QDesktopWidget>
#include <QSettings>
#include <QInputDialog>
#include <QMessageBox>
#include <QProcess>
#include <QState>
#include "../Model/HostModel.hpp"
#include "Request/LoginRequest.hpp"
#include "Request/AccountsRequest.hpp"
#include "Model/AccountModel.hpp"
#include "../Core.hpp"
#include "DesignerForm.hpp"
#include "AboutForm.hpp"

namespace DTF {
namespace Form {

LoginForm::LoginForm(QWidget *parent) :
    QDialog(parent),
    m_ui(new Ui::LoginForm),
    m_overlay(this)
{
    QSettings settings;
    m_ui->setupUi(this);
    CORE->setFrmMain(&m_mainForm);

    // Init status bar
    m_bar = new QStatusBar(this);
    m_bar->setContentsMargins(QMargins(7, 0, 0, 0));
    this->layout()->addWidget(m_bar);
    m_bar->addWidget(&m_statusInfoIcon);
    m_bar->addWidget(&m_statusLangIcon);
    m_bar->addWidget(&m_statusStyleIcon);
    m_bar->addWidget(&m_statusIcon);
    m_bar->addWidget(&m_statusConnection);
    m_statusInfoIcon.setIcon(QIcon(":/img/info_16x16.png"));
    m_statusStyleIcon.setIcon(QIcon(":/img/style_16x16.png"));

    m_ui->btnSave->setIconSize(QSize(21, 21));

    // Set fixed window size
    setFixedSize(this->size());

    // Center window to desktop
    this->move(QApplication::desktop()->availableGeometry().center()
                 - this->rect().center());

    m_ui->txtConnectionPort->setValidator(new QIntValidator(1, 65535, this));

    loadHosts();
    checkForm();
    languageChanged(settings.value("lang").toString());
    disconnected();

    m_ui->chkAutoLoad->setChecked(settings.value("connection/auto").toBool());
    m_ui->lstHosts->setCurrentText(
                settings.value("connection/last").toString());

    if(m_ui->lstHosts->count() == 1) {
        on_lstHosts_currentTextChanged(m_ui->lstHosts->currentText());
    }

    QObject::connect(&m_statusLangIcon, &QToolButton::clicked,
            this, &LoginForm::changeLanguage);

    QObject::connect(&m_statusStyleIcon, &QToolButton::clicked,
            this, &LoginForm::changeStyle);

    QObject::connect(&m_statusInfoIcon, &QToolButton::clicked,
            this, &LoginForm::about);

    QObject::connect(CORE->backend(), &Backend::connecting,
            this, &LoginForm::connecting);

    QObject::connect(CORE->backend()->stateOnline(), &QState::entered,
            this, &LoginForm::connected);

    QObject::connect(CORE->backend()->stateOffline(), &QState::entered,
            this, &LoginForm::disconnected);

    QObject::connect(CORE->backend(), &Backend::disconnected,
            this, &LoginForm::disconnected);

    QObject::connect(CORE->backend(), &Backend::socketError,
            this, &LoginForm::socketError);

    QObject::connect(CORE->backend(), &Backend::requestCompleted,
            this, &LoginForm::requestCompleted);

    QObject::connect(CORE->backend()->stateSessionValid(), &QState::entered,
                     this, &LoginForm::hide);

    QObject::connect(CORE->backend()->stateSessionValid(), &QState::exited,
                     this, &LoginForm::show);

    QObject::connect(CORE->backend()->stateSessionValid(), &QState::entered,
                     &m_mainForm, &MainForm::show);

    QObject::connect(this, &LoginForm::finished,
                     this, &LoginForm::on_frmLogin_finished);

    //if(m_ui->chkAutoLoad->isChecked())
      //  on_btnLoadAccounts_clicked();
    QTimer::singleShot(250, this, &LoginForm::init);
}

void LoginForm::languageChanged(QString lang)
{
    m_statusLangIcon.setIcon(QIcon(":/i18n/img/" + lang + ".png"));
    m_statusLangIcon.resize(16, 16);
}

void LoginForm::changeLanguage()
{
    QMap<QString, QString> languages;
    languages["English"] = "en_GB";
    languages["Deutsch"] = "de_DE";
    languages["中国"] = "cn_CN";

    QSettings settings;
    QList<QString> langs;
    langs << "English" << "Deutsch" << "中国";
    bool result = false;
    QString lang = QInputDialog::getItem(this, tr("Select language"),
                                         tr("Languages:"), langs,
                                         0, false, &result);

    if(result) {
        languageChanged(lang);
        settings.setValue("lang", languages[lang]);
        qApp->quit();
        QProcess::startDetached(qApp->arguments()[0], qApp->arguments());
    }
}

void LoginForm::changeStyle()
{
    QMap<QString, QString> styles;
    styles[tr("Light")] = "light";
    styles[tr("Dark")]  = "dark";

    QSettings settings;
    QList<QString> langs;
    langs << tr("Light") << tr("Dark");
    bool result = false;
    QString style = QInputDialog::getItem(this, tr("Select language"),
                                         tr("Languages:"), langs,
                                         0, false, &result);

    if(result) {
        settings.setValue("style", styles[style]);
        qApp->quit();
        QProcess::startDetached(qApp->arguments()[0], qApp->arguments());
    }
}

void LoginForm::socketError(QString error)
{
    m_overlay.message(tr("Error"), error, ":/img/warning.png");
    //disconnect();
}

void LoginForm::requestCompleted(Request::Request request)
{
    QString password = m_ui->txtPassword->text();
    QString username =
            request.getModel<Model::AccountModel>().username();
    QString salt = request.getModel<Model::AccountModel>().salt();


    switch(request.type()) {
        case Request::Request::getRequestType("LoginRequest"):
        qDebug("LoginRequest");
        if(!request.success())
            m_overlay.message(tr("Login error"),
                              request.lastError(), ":/img/warning.png");
        else
            m_overlay.hide();
        break;

        case Request::Request::getRequestType("AccountsRequest"):
        qDebug("AccountsRequest");
            if(!request.success())
                m_overlay.message(tr("Accounts error"),
                                  request.lastError(), ":/img/warning.png");
            else {
                QList<Model::AccountModel> accounts =
                        request.getModels<Model::AccountModel>();
                m_ui->lstAccounts->clear();
                foreach(auto account, accounts) {
                    QVariant data;
                    data.setValue(account);
                    m_ui->lstAccounts->addItem(account.username(), data);
                }
                QSettings settings;
                if(settings.value("connection/user").toString().length())
                    m_ui->lstAccounts->setCurrentText(settings.value("connection/user").toString());
                m_ui->txtPassword->setFocus();

                m_overlay.hide();
            }
        break;
    }
}

void LoginForm::resizeEvent(QResizeEvent *event)
{
    QDialog::resizeEvent(event);
    m_overlay.resizeEvent(event);
}

LoginForm::~LoginForm()
{
    DesignerForm::closeAll();
    if(CORE->backend()->session().isValid()) {
        qDebug() << "Session valid";
        CORE->backend()->sessionLogout();
    }else qDebug() << "Session not valid " + CORE->backend()->session().token();

    disconnect();
    QSettings settings;
    settings.setValue("connection/auto", m_ui->chkAutoLoad->isChecked());
    settings.setValue("connection/last", m_ui->lstHosts->currentText());

    delete m_ui;
}

void LoginForm::on_btnSave_clicked()
{
    QString selectedHost;
    if(m_ui->btnSave->text() == tr("Add")) {
        selectedHost = m_ui->txtConnectionName->text();
    } else {
        selectedHost = m_ui->lstHosts->currentText();
        CORE->deleteHostByName(selectedHost);
    }

    Model::HostModel host;
    host.setName(m_ui->txtConnectionName->text());
    host.setHost(m_ui->txtConnectionHost->text());
    host.setPort(m_ui->txtConnectionPort->text().toUInt());

    CORE->addHost(host);
    loadHosts();
    m_ui->lstHosts->setCurrentText(selectedHost);
    m_ui->tabContent->setCurrentIndex(0);
    on_lstHosts_currentTextChanged("");
    on_btnLoadAccounts_clicked();

    on_lstHosts_currentTextChanged(m_ui->lstHosts->currentText());
}

void LoginForm::loadHosts()
{
    m_init = true;
    m_ui->lstHosts->clear();
    foreach(Model::HostModel model, CORE->getHosts()) {
        QVariant data;
        data.setValue(model);
        m_ui->lstHosts->addItem(model.name(), data);
    }

    m_init = false;
}

void LoginForm::saveHosts()
{
    QList<Model::HostModel> hosts;
    for(int i = 0; i < m_ui->lstHosts->count(); i++) {
        hosts << m_ui->lstHosts->itemData(i).value<Model::HostModel>();
    }

    CORE->setHosts(hosts);
}

void LoginForm::checkForm()
{
    if(m_ui->txtConnectionHost->text().trimmed().isEmpty() ||
            m_ui->txtConnectionName->text().trimmed().isEmpty() ||
            m_ui->txtConnectionPort->text().trimmed().isEmpty()) {
        m_ui->btnSave->setEnabled(false);
    } else
        m_ui->btnSave->setEnabled(true);

    if(m_ui->txtConnectionHost->text().trimmed().isEmpty() ||
            m_ui->txtPassword->text().trimmed().isEmpty() ||
            m_ui->lstAccounts->currentText().trimmed().isEmpty()) {
        m_ui->btnLogin->setEnabled(false);
    } else {
        QSettings settings;
        settings.setValue("connection/user", m_ui->lstAccounts->currentText());
        m_ui->btnLogin->setEnabled(true);
    }

    QString hostName = m_ui->txtConnectionName->text();
    if(hostName.length() && CORE->hostExists(hostName)) {
        m_ui->btnSave->setText(tr("Save"));
        m_ui->btnSave->setIcon(QIcon(":/img/save_16x16.png"));
    } else {
        m_ui->btnSave->setText(tr("Add"));
        m_ui->btnSave->setIcon(QIcon(":/img/add_16x16.png"));
    }
}

void LoginForm::on_btnAddHost_clicked()
{
    m_ui->txtConnectionHost->clear();

    m_ui->txtConnectionHost->setText("127.0.0.1");
    m_ui->txtConnectionPort->setText("10001");

    qint32 i = 1;
    QString hostName = tr("New Host");

    while(m_ui->lstHosts->findText(hostName) != -1) {
      hostName = tr("New Host") + " (" + QString::number(i) + ")";
      i++;

      if(i == 99) {
        break;
      }
    }

    m_ui->txtConnectionName->setText(hostName);
    m_ui->tabContent->setCurrentIndex(1);
    m_ui->txtConnectionName->setFocus();
}

void LoginForm::on_btnRemoveHost_clicked()
{
    int retVal = QMessageBox::question(this, tr("Delete host"),
                          tr("Are you sure you want to delete this host?"));

    if(retVal == QMessageBox::Yes) {
        m_ui->lstAccounts->clear();
        CORE->deleteHostByName(m_ui->lstHosts->currentText());

        loadHosts();
        on_lstHosts_currentTextChanged(m_ui->lstHosts->currentText());
    }
}

void LoginForm::on_lstHosts_currentTextChanged(const QString &arg1)
{
    if(m_init)
        return;

    disconnect();
    if(arg1.length()) {
        Model::HostModel host =
                m_ui->lstHosts->currentData().value<Model::HostModel>();
        m_ui->txtConnectionName->setText(host.name());
        m_ui->txtConnectionHost->setText(host.host());
        m_ui->txtConnectionPort->setText(QString::number(host.port()));

        m_ui->btnRemoveHost->setEnabled(true);
        m_ui->tabLogin->setEnabled(true);
        CORE->backend()->setCurrentHost(host);
        if(m_ui->chkAutoLoad->isChecked()) {
            on_btnLoadAccounts_clicked();
        }
    } else {
        m_ui->btnRemoveHost->setEnabled(false);
        m_ui->txtConnectionName->clear();
        m_ui->txtConnectionHost->clear();
        m_ui->txtConnectionPort->clear();
        m_ui->txtPassword->clear();
        m_ui->lstAccounts->clear();
        m_ui->tabLogin->setEnabled(false);
    }


    checkForm();
    m_ui->tabContent->setCurrentIndex(0);
    m_ui->lstAccounts->setFocus();
}

void LoginForm::on_lstAccounts_currentTextChanged(const QString &arg1)
{
    Q_UNUSED(arg1);
    checkForm();
}

void LoginForm::on_txtPassword_textChanged(const QString &arg1)
{
    Q_UNUSED(arg1);
    checkForm();
}

void LoginForm::on_txtConnectionName_textChanged(const QString &arg1)
{
    Q_UNUSED(arg1);
    checkForm();
}

void LoginForm::on_txtConnectionHost_textChanged(const QString &arg1)
{
    Q_UNUSED(arg1);
    checkForm();
}

void LoginForm::on_txtConnectionPort_textChanged(const QString &arg1)
{
    Q_UNUSED(arg1);
    checkForm();
}

void LoginForm::on_btnLogin_clicked()
{
    m_overlay.show("Login please wait", "Sending request");

    QString username = m_ui->lstAccounts->currentText();
    QString password = m_ui->txtPassword->text();

    connect();

    CORE->backend()->request(new Request::LoginRequest(username, password));

    m_ui->txtPassword->clear();

}

void LoginForm::on_btnLoadAccounts_clicked()
{
    m_overlay.show(tr("Loading accounts"), "Please wait");
    m_ui->txtPassword->clear();
    m_ui->lstAccounts->clear();

    connect();

    CORE->backend()->request(new Request::AccountsRequest);
}

void LoginForm::connecting()
{
    m_overlay.setText2(tr("Connecting"));
    m_statusConnection.setText(tr("Connecting"));
    m_statusIcon.setPixmap(
                QPixmap::fromImage(QImage(":/img/offline_16x16.png")));
}

void LoginForm::connected()
{
    m_overlay.setText2("Connected");
    m_statusConnection.setText(tr("Connected"));
    m_statusIcon.setPixmap(
                QPixmap::fromImage(QImage(":/img/online_16x16.png")));
}

void LoginForm::disconnected()
{
    m_statusConnection.setText(tr("Disconnected"));
    m_statusIcon.setPixmap(
                QPixmap::fromImage(QImage(":/img/offline_16x16.png")));
}

void LoginForm::disconnect()
{
    QObject::disconnect(CORE->backend(), &Backend::socketError,
            this, &LoginForm::socketError);

    CORE->backend()->socket()->close();
}

void LoginForm::init()
{
    //on_lstHosts_currentTextChanged(m_ui->lstHosts->currentText());
}

void LoginForm::connect()
{
    if(!CORE->backend()->state()->configuration().contains(
                CORE->backend()->stateOnline())) {
        QObject::connect(CORE->backend(), &Backend::socketError,
                this, &LoginForm::socketError);
        QMetaObject::invokeMethod(CORE->backend(), "connect");
    }
}

void LoginForm::on_frmLogin_finished(int result)
{
    Q_UNUSED(result);
    m_mainForm.close();
}

void LoginForm::about()
{
    AboutForm *form = new AboutForm();
    form->show();
}

} // namespace Form
} // namespace DTF

void DTF::Form::LoginForm::on_lstAccounts_currentIndexChanged(int index)
{
    m_ui->txtPassword->setFocus();
}
