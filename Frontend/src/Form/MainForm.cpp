#include "MainForm.hpp"
#include "ui_MainForm.h"
#include "../Core.hpp"

namespace DTF {
namespace Form {

MainForm::MainForm(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainForm),
    m_overlay(this)
{
    ui->setupUi(this);

    connect(CORE->backend()->stateSessionValid(), &QState::entered,
            this, &MainForm::sessionValid);

    connect(CORE->backend()->stateSessionValid(), &QState::exited,
            this, &MainForm::sessionInvalid);
}

MainForm::~MainForm()
{
    delete ui;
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
