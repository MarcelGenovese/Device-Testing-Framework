#include "MainForm.hpp"
#include "ui_MainForm.h"
#include "../Core.hpp"
#include <QDesktopWidget>
#include "AccountControlForm.hpp"

namespace DTF {
namespace Form {

MainForm::MainForm(QWidget *parent) :
    QMainWindow(parent),
    m_ui(new Ui::MainForm),
    m_overlay(this)
{
    m_ui->setupUi(this);

    connect(CORE->backend()->stateSessionValid(), &QState::entered,
            this, &MainForm::sessionValid);

    connect(CORE->backend(), &Backend::requestCompleted,
            this, &MainForm::requestCompleted);

    QWidget* spSession = new QWidget(this);
    spSession->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    // Center window to desktop
    this->move(QApplication::desktop()->availableGeometry().center()
                 - this->rect().center());

    m_ui->tbSession->insertWidget(m_ui->actionAbout, spSession);
}

MainForm::~MainForm()
{
    delete m_ui;
}

void MainForm::sessionInvalid()
{
    m_overlay.message(tr("Connection error"), tr("Session invalid"),
                      ":/img/warning.png", true);
}

void MainForm::sessionValid()
{
    connect(CORE->backend()->stateSessionValid(), &QState::exited,
            this, &MainForm::sessionInvalid);

    m_overlay.hide();
}

void MainForm::resizeEvent(QResizeEvent *event)
{
    QMainWindow::resizeEvent(event);
    m_overlay.resizeEvent(event);
}

void MainForm::requestCompleted(Request::Request request)
{
    switch(request.type()) {
        case Request::Request::getRequestType("LogoutRequest"):
            requestLogout(request);
        break;
    }
}

void MainForm::requestLogout(Request::Request request)
{
    if(request.success()) {
        disconnect(CORE->backend()->stateSessionValid(), &QState::exited,
                this, &MainForm::sessionInvalid);
        close();
    } else
        on_actionDisconnect_triggered(); // Anything went wrong so disconnect
}

} // namespace Form
} // namespace DTF

void DTF::Form::MainForm::on_actionExit_triggered()
{
    qApp->quit();
}

void DTF::Form::MainForm::on_actionDisconnect_triggered()
{
    disconnect(CORE->backend()->stateSessionValid(), &QState::exited,
            this, &MainForm::sessionInvalid);

    CORE->frmLogin()->disconnect();
    close();
}

void DTF::Form::MainForm::on_actionLogout_triggered()
{
    CORE->backend()->sessionLogout();
}

void DTF::Form::MainForm::on_actionAccounts_triggered()
{

    for(int i = 0; i < m_ui->layoutContent->count(); i++) {
        if(m_ui->layoutContent->itemAt(i)->widget()->metaObject()->className()
                != QString("AccountControlForm")) {
            m_ui->layoutContent->itemAt(i)->widget()->close();
            m_ui->layoutContent->itemAt(i)->widget()->deleteLater();
        }
    }

    if(!m_ui->layoutContent->count()) {
        AccountControlForm *form = new AccountControlForm();

        m_ui->layoutContent->addWidget(form);
        m_ui->pages->setCurrentIndex(1);

        connect(form, &AccountControlForm::destroyed,
                this, &MainForm::showContent);
    }
}

void DTF::Form::MainForm::showContent()
{
    m_ui->pages->setCurrentIndex(0);
}
