#include "MainForm.hpp"
#include "ui_MainForm.h"
#include "../Core.hpp"
#include <QDesktopWidget>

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

    connect(CORE->backend()->stateSessionValid(), &QState::exited,
            this, &MainForm::sessionInvalid);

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
    m_overlay.hide();
}

void MainForm::resizeEvent(QResizeEvent *event)
{
    QMainWindow::resizeEvent(event);
    m_overlay.resizeEvent(event);
}

} // namespace Form
} // namespace DTF

void DTF::Form::MainForm::on_actionExit_triggered()
{
    qApp->quit();
}

void DTF::Form::MainForm::on_actionDisconnect_triggered()
{
    CORE->frmLogin()->disconnect();
    close();
}

void DTF::Form::MainForm::on_actionLogout_triggered()
{
    // Send session destroy to backend here.
}
