#include "MainForm.hpp"
#include "ui_MainForm.h"
#include "../Core.hpp"
#include <QDesktopWidget>
#include <QLabel>
#include "Model/RoleModel.hpp"
#include "AccountControlForm.hpp"
#include "ProgramControlForm.hpp"
#include "ModuleControlForm.hpp"
#include "LogControlForm.hpp"
#include "InterfaceControl.hpp"
#include "ReportControlForm.hpp"
#include "Request/SessionGainMasterRequest.hpp"
#include <QMessageBox>
#include "Request/ProgramStartRequest.hpp"
#include "Request/ProgramStopRequest.hpp"
#include "Request/ProgramPauseRequest.hpp"
#include "Request/ProgramsRequest.hpp"
#include "Request/ProgramLoadRequest.hpp"
#include "Request/ProgramUnloadRequest.hpp"
#include <QInputDialog>
#include <QPushButton>
#include <QDir>
#include <QTemporaryFile>
#include <QTextStream>
#include "Model/UncaughtExceptionModel.hpp"
#include "ScriptExceptionForm.hpp"
#include "TemplateControlForm.hpp"
#include "AboutForm.hpp"
#include "../QmlProvider.hpp"
#include "DebugLogForm.hpp"

namespace DTF {
namespace Form {

MainForm::MainForm(QWidget *parent) :
    m_engine(new QQmlEngine),
    QMainWindow(parent),
    m_ui(new Ui::MainForm),
    m_overlay(this)
{
    qmlRegisterType<QmlProvider>("DTF", 1, 0, "Backend");
    m_ui->setupUi(this);

    connect(CORE->backend()->stateSessionValid(), &QState::entered,
            this, &MainForm::sessionValid);

    connect(CORE->backend(), &Backend::requestCompleted,
            this, &MainForm::requestCompleted);

    connect(CORE->backend(), &Backend::sessionChanged,
            this, &MainForm::sessionChanged);

    QWidget* spSession = new QWidget(this);
    spSession->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    // Center window to desktop
    this->move(QApplication::desktop()->availableGeometry().center()
                 - this->rect().center());

    m_ui->tbSession->insertWidget(m_ui->actionAbout, spSession);

    // Generate statusbar
    QLabel* sessionLabel = new QLabel(this);
    sessionLabel->setText(tr("Session type:"));
    m_ui->statusbar->setContentsMargins(QMargins(7, 0, 0, 0));
    m_ui->statusbar->addWidget(&m_statusIcon);
    m_ui->statusbar->addWidget(&m_statusConnection);
    m_ui->statusbar->addWidget(&m_statusSessionTypeIcon);
    m_ui->statusbar->addWidget(sessionLabel);
    m_ui->statusbar->addWidget(&m_statusSessionType);
    m_ui->statusbar->addWidget(&m_statusAccountIcon);
    m_ui->statusbar->addWidget(&m_statusAccountName);
    m_ui->statusbar->addWidget(&m_statusProgramIcon);
    m_ui->statusbar->addWidget(&m_statusProgramName);

    connect(&m_statusSessionType, &QToolButton::clicked,
            this, &MainForm::on_statusSessionType_clicked);

    connect(CORE->backend()->stateOnline(), &QState::entered,
            this, &MainForm::connected);

    connect(CORE->backend()->stateOffline(), &QState::entered,
            this, &MainForm::disconnected);

    connect(CORE->backend()->stateProgramLoaded(), &QState::entered,
            this, &MainForm::programLoaded);

    connect(CORE->backend()->stateProgramUnloaded(), &QState::entered,
            this, &MainForm::programUnloaded);

    connect(CORE->backend()->stateProgramStopped(), &QState::entered,
            this, &MainForm::programStopped);

    connect(CORE->backend()->stateProgramPaused(), &QState::entered,
            this, &MainForm::programPaused);

    connect(CORE->backend()->stateProgramStarted(), &QState::entered,
            this, &MainForm::programStarted);

    connect(CORE->backend(), &Backend::interfaceSignal,
            this, &MainForm::interfaceSignal);

    checkProgramControls();

    m_widget = new QQuickWidget(m_engine, Q_NULLPTR);
    m_widget->setClearColor(QApplication::palette().window().color());
    m_widget->setResizeMode(QQuickWidget::SizeRootObjectToView);
    m_ui->verticalLayout->addWidget(m_widget);

    m_quickOverlay = new MG::Qt::Overlay(m_widget);
    //m_quickOverlay->show("xfdfsd");
}

void MainForm::connected()
{
    m_statusConnection.setText(tr("Connected"));
    m_statusIcon.setPixmap(
                QPixmap::fromImage(QImage(":/img/online_16x16.png")));
}

void MainForm::disconnected()
{
    m_statusConnection.setText(tr("Disconnected"));
    m_statusIcon.setPixmap(
                QPixmap::fromImage(QImage(":/img/offline_16x16.png")));
}

void MainForm::on_statusSessionType_clicked()
{
    QMessageBox::StandardButton result;
    result = QMessageBox::question(this, tr("Master privileges"),
                                   tr("Are you sure you want to gain master prvileges? A currently valid master session will be transformed into a slave session."),
                                   QMessageBox::Yes | QMessageBox::No);
    if(result == QMessageBox::Yes) {
        Request::SessionGainMasterRequest *request = new Request::SessionGainMasterRequest();
        CORE->backend()->request(request);
    }
}

MainForm::~MainForm()
{
    for(int i = 0; i < m_ui->layoutContent->count(); i++) {
        disconnect(m_ui->layoutContent->itemAt(i)->widget(),
                   &AccountControlForm::destroyed,
                    this, &MainForm::showContent);
    }
    delete m_engine;
    delete m_ui;
}

MG::Qt::Overlay *MainForm::overlay()
{
    return &m_overlay;
}

void MainForm::setInterface(Model::InterfaceModel iface)
{
    //delete m_engine;
    //m_engine = new QQmlEngine;
    QFile file(QDir::tempPath() + "/dtf." + QString::number(iface.id()) + ".gui");

    //QTemporaryFile file;
    //file.setAutoRemove(true);
    if(!file.open(QIODevice::WriteOnly)) {
        qDebug() << "Error opening temp file for gui code";
        return;
    }

    iface.setCode(iface.code().replace("[HOSTNAME]", CORE->backend()->currentHost()->host()));
    QTextStream stream(&file);
    stream << iface.code().toLatin1();
    stream.flush();
    file.flush();
    file.close();

    //if(m_widget != 0) {
        //m_ui->verticalLayout->removeWidget(m_widget);
        //m_widget->deleteLater(); // Possible Memoryleak!
        //delete m_widget;
    //}

    if(m_ui->actionDevel_Mode->isChecked())
        m_engine->clearComponentCache();

    m_widget->setSource(QUrl::fromLocalFile(file.fileName()));

    auto errors = m_widget->errors();
    foreach(auto error, errors) {
        Model::ProgramModel program;
        program.setName(iface.title());
        Model::UncaughtExceptionModel exception;
        exception.setText(error.description());
        exception.setLine(error.line());
        exception.setProgram(program);

        if(m_ui->actionDevel_Mode->isChecked()) {
            qDebug() << exception.text() + " on line: " + QString::number(exception.line());
        } else {
            Form::ScriptExceptionForm *form = new Form::ScriptExceptionForm(exception);
            form->show();
            on_actionStop_triggered();
        }

        break;
    }
    //m_engine.setObjectOwnership(m_widget, QQmlEngine::CppOwnership);
    m_engine->collectGarbage();
    sessionValid();

    //m_widget->show();
}

void MainForm::sessionInvalid()
{
    clearLayoutContent();
    m_overlay.message(tr("Connection error"), tr("Session invalid"),
                      ":/img/warning.png", true);

    m_statusSessionType.setText(tr("Invalid"));
    m_statusSessionType.setEnabled(false);

    m_sessionInvalid = true;

    DesignerForm::closeAll();
}

void MainForm::sessionValid()
{
    connect(CORE->backend()->stateSessionValid(), &QState::exited,
            this, &MainForm::sessionInvalid);

    if(m_sessionInvalid) {
        m_overlay.hide();
        m_sessionInvalid = false;
    }

    m_statusAccountName.setText(CORE->backend()->session().account().username());

    if(CORE->backend()->session().account().role().name() == "Admin") {
        m_statusAccountIcon.setPixmap(
                    QPixmap::fromImage(QImage(":/img/admin_16x16.png")));
    } else {
        m_statusAccountIcon.setPixmap(
                    QPixmap::fromImage(QImage(":/img/user_16x16.png")));
    }

    if(CORE->backend()->session().isMaster()) {
        checkProgramControls();

        if(m_widget) {
            m_widget->setEnabled(true);
            if(m_widget->rootObject())
                m_widget->rootObject()->setProperty("enabled", true);
        }
        m_statusSessionType.setText(tr("Master"));
        m_statusSessionType.setEnabled(false);
        m_statusSessionTypeIcon.setPixmap(
                    QPixmap::fromImage(QImage(":/img/unlock_16x16.png")));
    } else {
        resetProgramControls();
        if(m_widget) {
            m_widget->setEnabled(false);
            if(m_widget->rootObject())
                m_widget->rootObject()->setProperty("enabled", false);
        }
        m_statusSessionType.setText(tr("Slave"));
        m_statusSessionType.setEnabled(true);
        m_statusSessionTypeIcon.setPixmap(
                    QPixmap::fromImage(QImage(":/img/lock_16x16.png")));
    }

    if(CORE->backend()->session().account().role().id() != Model::RoleModel::AdminRole) {
        m_ui->actionAccounts->setEnabled(false);
        m_ui->actionModules->setEnabled(false);
        m_ui->actionLog->setEnabled(false);
        m_ui->actionPrograms->setEnabled(false);
        m_ui->actionActionInterface->setEnabled(false);
        m_ui->actionTemplates->setEnabled(false);
    } else {
        m_ui->actionAccounts->setEnabled(true);
        m_ui->actionModules->setEnabled(true);
        m_ui->actionLog->setEnabled(true);
        m_ui->actionPrograms->setEnabled(true);
        m_ui->actionActionInterface->setEnabled(true);
        m_ui->actionTemplates->setEnabled(true);
    }
}

void MainForm::sessionChanged()
{
    sessionValid();
    if(CORE->backend()->session().isMaster()) {
        m_overlay.message(tr("Session changed"),
                          tr("You have gained master privileges from ") +
                          CORE->backend()->session().transformUsername() + " now!",
                          ":/img/warning.png");
        checkProgramControls();
    } else {
        m_overlay.message(tr("Session changed"),
                          tr("You lost master privileges by ") +
                          CORE->backend()->session().transformUsername(),
                          ":/img/warning.png");
    }
}

void MainForm::resizeEvent(QResizeEvent *event)
{
    QMainWindow::resizeEvent(event);
    m_overlay.resizeEvent(event);

    if(m_quickOverlay)
        m_quickOverlay->resizeEvent(event);
}

void MainForm::requestCompleted(Request::Request request)
{
    switch(request.type()) {
        case Request::Request::getRequestType("LogoutRequest"):
            requestLogout(request);
        break;

        case Request::Request::getRequestType("ProgramsRequest"):
            requestPrograms(request);
        break;

        case Request::Request::getRequestType("ProgramStartRequest"):
            requestProgramStart(request);
        break;

        case Request::Request::getRequestType("ProgramStopRequest"):
            requestProgramStop(request);
        break;

        case Request::Request::getRequestType("ProgramPauseRequest"):
            requestProgramPause(request);
        break;

        case Request::Request::getRequestType("ProgramLoadRequest"):
            requestProgramLoad(request);
        break;

        case Request::Request::getRequestType("ProgramUnloadRequest"):
            requestProgramUnload(request);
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
        on_actionDisconnect_triggered(); // Something went wrong so disconnect
}

void MainForm::requestProgramStart(Request::Request request)
{
    if(request.success()) {
        m_overlay.message(tr("Start Program"), tr("Programm has been started."));
    } else {
        m_overlay.message(tr("Start Program"), request.lastError(), ":/img/warning.png");
    }
}

void MainForm::requestPrograms(Request::Request request)
{
    if(request.success() && m_programsRequested) {
        QList<QString> programs;
        bool result = false;

        QList<Model::ProgramModel> programObjList =
                request.getModels<Model::ProgramModel>();

        foreach(auto program, programObjList) {
            programs << program.name();
        }

        QString selected = QInputDialog::getItem(this, tr("Select program"),
                                             tr("Programs:"), programs,
                                             0, false, &result);

        if(result) {
            m_overlay.show(tr("Load program"), tr("Loading program ") + selected);
            foreach(auto program, programObjList) {
                if(program.name() == selected) {
                    Request::ProgramLoadRequest* request =
                            new Request::ProgramLoadRequest(program);

                    CORE->backend()->request(request);
                    break;
                }
            }
        } else
            m_overlay.hide();
    } else if(m_programsRequested) {
        m_overlay.message(tr("Load program"), request.lastError());
    }

    m_programsRequested = false;
}

void MainForm::requestProgramStop(Request::Request request)
{
    if(request.success()) {
        m_overlay.message(tr("Stop Program"), tr("Programm has been stopped."));
    } else {
        m_overlay.message(tr("Stop Program"), request.lastError(), ":/img/warning.png");
    }
}

void MainForm::requestProgramPause(Request::Request request)
{
    if(request.success()) {
        m_overlay.message(tr("Pause Program"), tr("Programm has been paused."));
    } else {
        m_overlay.message(tr("Pause Program"), request.lastError(), ":/img/warning.png");
    }
}

void MainForm::requestProgramLoad(Request::Request request)
{
    if(request.success()) {
        m_overlay.message(tr("Load Program"), tr("Programm has been loaded."));
    } else {
        m_overlay.message(tr("Load Program"), request.lastError(), ":/img/warning.png");
    }
}

void MainForm::requestProgramUnload(Request::Request request)
{
    if(request.success()) {
        m_overlay.message(tr("Unload Program"), tr("Programm has been unloaded."));
        m_statusProgramName.setText(tr("-unloaded-"));
    } else {
        m_overlay.message(tr("Unload Program"), request.lastError(), ":/img/warning.png");
    }
}

void MainForm::programUnloaded()
{
    if(CORE->backend()->session().isMaster()) {
        m_ui->actionLoad_Program->setEnabled(true);
        m_ui->actionUnload->setEnabled(false);
        m_ui->actionStart->setEnabled(false);
        m_ui->actionStop->setEnabled(false);
        m_ui->actionPause->setEnabled(false);

        m_statusProgramName.setText(tr("No program loaded"));
        m_statusProgramIcon.setPixmap(
                    QPixmap::fromImage(QImage(":/img/priority_2.png")));
    }
}

void MainForm::programLoaded()
{
    if(CORE->backend()->session().isMaster()) {
        m_ui->actionLoad_Program->setEnabled(false);
        m_ui->actionUnload->setEnabled(true);
        m_ui->actionStart->setEnabled(true);
        m_ui->actionStop->setEnabled(false);
        m_ui->actionPause->setEnabled(false);

        m_statusProgramName.setText(CORE->backend()->program().name());
        m_statusProgramIcon.setPixmap(
                    QPixmap::fromImage(QImage(":/img/refresh_16x16.png")));
    }
}

void MainForm::programStarted()
{
    if(CORE->backend()->session().isMaster()) {
        m_ui->actionLoad_Program->setEnabled(false);
        m_ui->actionUnload->setEnabled(false);
        m_ui->actionStart->setEnabled(false);
        m_ui->actionStop->setEnabled(true);
        m_ui->actionPause->setEnabled(true);
    }
}

void MainForm::programStopped()
{
    if(CORE->backend()->session().isMaster()) {
        m_ui->actionLoad_Program->setEnabled(false);
        m_ui->actionUnload->setEnabled(true);
        m_ui->actionStart->setEnabled(true);
        m_ui->actionStop->setEnabled(false);
        m_ui->actionPause->setEnabled(false);
    }
}

void MainForm::programPaused()
{
    resetProgramControls();
    if(CORE->backend()->session().isMaster()) {
        m_ui->actionLoad_Program->setEnabled(false);
        m_ui->actionUnload->setEnabled(false);
        m_ui->actionStart->setEnabled(false);
        m_ui->actionStop->setEnabled(false);
        m_ui->actionPause->setEnabled(true);
    }

    // Change pause icon here to resume
}

void MainForm::interfaceSignal(Model::InterfaceSignalModel model)
{
    QQuickItem* item = m_widget->rootObject()->findChild<QQuickItem*>(model.object());

    if(item) {
        QVariant param = model.param();
        QString property = model.property();
        item->setProperty(property.toStdString().c_str(), param);
        qDebug() << "Set property " << property << " to value " << param;
    }
}

} // namespace Form
} // namespace DTF

void DTF::Form::MainForm::on_actionExit_triggered()
{
    qApp->quit();
}

void DTF::Form::MainForm::on_actionDisconnect_triggered()
{
    clearLayoutContent();
    disconnect(CORE->backend()->stateSessionValid(), &QState::exited,
            this, &MainForm::sessionInvalid);

    CORE->backend()->sessionLogout();
    CORE->frmLogin()->disconnect();
    close();
}

void DTF::Form::MainForm::on_actionLogout_triggered()
{
    clearLayoutContent();
    CORE->backend()->sessionLogout();
}

void DTF::Form::MainForm::on_actionAccounts_triggered()
{
    //clearLayoutContent();
    if(!m_ui->layoutContent->count()) {
        AccountControlForm *form = new AccountControlForm();

        //m_ui->layoutContent->addWidget(form);
        form->show();
        //m_ui->pages->setCurrentIndex(1);

        //connect(form, &AccountControlForm::destroyed,
          //      this, &MainForm::showContent);
    }
}

void DTF::Form::MainForm::showContent()
{
    m_ui->pages->setCurrentIndex(0);
}

void DTF::Form::MainForm::clearLayoutContent()
{
    for(int i = 0; i < m_ui->layoutContent->count(); i++) {
        m_ui->layoutContent->itemAt(i)->widget()->close();
        //m_ui->layoutContent->itemAt(i)->widget()->deleteLater();
        delete m_ui->layoutContent->itemAt(i)->widget();
    }
}

void DTF::Form::MainForm::checkProgramControls()
{
    QStateMachine *state = CORE->backend()->stateProgram();

    if(state->configuration().contains(CORE->backend()->stateProgramUnloaded())) {
        programUnloaded();
    }

    if(state->configuration().contains(CORE->backend()->stateProgramLoaded())) {
        programLoaded();

        if(state->configuration().contains(CORE->backend()->stateProgramStarted())) {
            programStarted();
        }

        if(state->configuration().contains(CORE->backend()->stateProgramStopped())) {
            programStopped();
        }

        if(state->configuration().contains(CORE->backend()->stateProgramPaused())) {
            programPaused();
        }
    }
}

void DTF::Form::MainForm::resetProgramControls()
{
    m_ui->actionLoad_Program->setEnabled(false);
    m_ui->actionUnload->setEnabled(false);
    m_ui->actionStart->setEnabled(false);
    m_ui->actionStop->setEnabled(false);
    m_ui->actionPause->setEnabled(false);
}

void DTF::Form::MainForm::on_actionPrograms_triggered()
{
    //clearLayoutContent();
    if(!m_ui->layoutContent->count()) {
        ProgramControlForm *form = new ProgramControlForm();

        //m_ui->layoutContent->addWidget(form);
        form->show();
        //m_ui->pages->setCurrentIndex(1);

        //connect(form, &ProgramControlForm::destroyed,
                //this, &MainForm::showContent);
    }
}

void DTF::Form::MainForm::on_actionModules_triggered()
{
    //clearLayoutContent();
    if(!m_ui->layoutContent->count()) {
        ModuleControlForm *form = new ModuleControlForm();

        //m_ui->layoutContent->addWidget(form);
        form->show();
        //m_ui->pages->setCurrentIndex(1);

        //connect(form, &ModuleControlForm::destroyed,
          //      this, &MainForm::showContent);
    }
}

void DTF::Form::MainForm::on_actionLog_triggered()
{
    //clearLayoutContent();
    if(!m_ui->layoutContent->count()) {
        LogControlForm *form = new LogControlForm();

        //m_ui->layoutContent->addWidget(form);
        form->show();
        //m_ui->pages->setCurrentIndex(1);

        //connect(form, &LogControlForm::destroyed,
          //      this, &MainForm::showContent);
    }
}

void DTF::Form::MainForm::on_actionStart_triggered()
{
    m_overlay.show(tr("Start program"), tr("Sending request to start the program."));
    Request::ProgramStartRequest *request = new Request::ProgramStartRequest();
    CORE->backend()->request(request);
}

void DTF::Form::MainForm::on_actionPause_triggered()
{
    m_overlay.show(tr("Pause program"), tr("Sending request to pause the program."));
    Request::ProgramPauseRequest *request = new Request::ProgramPauseRequest();
    CORE->backend()->request(request);
}

void DTF::Form::MainForm::on_actionStop_triggered()
{
    m_overlay.show(tr("Stop program"), tr("Sending request to stop the program."));
    Request::ProgramStopRequest *request = new Request::ProgramStopRequest();
    CORE->backend()->request(request);
}

void DTF::Form::MainForm::on_actionLoad_Program_triggered()
{
    m_programsRequested = true;
    m_overlay.show(tr("Load program"), tr("Getting programm list."));
    Request::ProgramsRequest *request = new Request::ProgramsRequest();
    CORE->backend()->request(request);
}

void DTF::Form::MainForm::on_actionUnload_triggered()
{
    m_overlay.show(tr("Unload program"), tr("Sending request to unload the program."));
    Request::ProgramUnloadRequest *request = new Request::ProgramUnloadRequest();
    CORE->backend()->request(request);
}

void DTF::Form::MainForm::on_actionReport_triggered()
{
    //clearLayoutContent();
    if(!m_ui->layoutContent->count()) {
        ReportControlForm *form = new ReportControlForm();

        //m_ui->layoutContent->addWidget(form);
        form->show();
        //m_ui->pages->setCurrentIndex(1);

        //connect(form, &ReportControlForm::destroyed,
          //      this, &MainForm::showContent);
    }
}

void DTF::Form::MainForm::on_actionActionInterface_triggered()
{
    //clearLayoutContent();
    if(!m_ui->layoutContent->count()) {
        InterfaceControl *form = new InterfaceControl();

        //m_ui->layoutContent->addWidget(form);
        form->show();
        //m_ui->pages->setCurrentIndex(1);

        //connect(form, &ProgramControlForm::destroyed,
                //this, &MainForm::showContent);
    }
}


void DTF::Form::MainForm::on_actionTemplates_triggered()
{
    //clearLayoutContent();
    if(!m_ui->layoutContent->count()) {
        TemplateControlForm *form = new TemplateControlForm();

        //m_ui->layoutContent->addWidget(form);
        form->show();
        //m_ui->pages->setCurrentIndex(1);

        //connect(form, &ProgramControlForm::destroyed,
                //this, &MainForm::showContent);
    }
}

void DTF::Form::MainForm::on_actionAbout_triggered()
{
    AboutForm *form = new AboutForm();
    form->show();
}

void DTF::Form::MainForm::on_actionDebug_Log_triggered()
{
    DebugLogForm *form = new DebugLogForm();
    form->show();
}
