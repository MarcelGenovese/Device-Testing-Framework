#include "LogControlForm.hpp"
#include "ui_LogControlForm.h"

#include "Request/LogsRequest.hpp"
#include "Request/LogClearRequest.hpp"
#include "Request/AccountsRequest.hpp"
#include "../Core.hpp"
#include <QMessageBox>
#include "Model/FilterModel.hpp"
#include "Model/AccountModel.hpp"
#include "Model/LogModel.hpp"
#include <QIcon>
#include <QDesktopWidget>

namespace DTF {
namespace Form {

LogControlForm::LogControlForm(QWidget *parent) :
    QWidget(parent),
    m_ui(new Ui::LogControlForm)
{
    m_ui->setupUi(this);
    m_ui->lstLog->setColumnWidth(0, 40);
    m_ui->lstLog->setColumnWidth(1, 25);
    m_ui->lstLog->setColumnWidth(2, 75);
    m_ui->lstLog->setColumnWidth(3, 70);
    m_ui->lstLog->setColumnWidth(4, 90);
    m_ui->lstLog->setColumnWidth(5, 320);
    m_ui->lstLog->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_ui->lstLog->setSelectionMode(QAbstractItemView::SingleSelection);

    setAttribute(Qt::WA_DeleteOnClose);

    connect(CORE->backend(), &Backend::requestCompleted,
            this, &LogControlForm::onRequestFinished);

    CORE->frmMain()->overlay()->show(tr("Loading accounts"));

    m_ui->txtDateTime->setDateTime(QDateTime::currentDateTime());

    QTimer::singleShot(0, this, &LogControlForm::sendAccountsRequest);


    // Center window to desktop
    this->move(QApplication::desktop()->availableGeometry().center()
                 - this->rect().center());
}

LogControlForm::~LogControlForm()
{
    delete m_ui;
}

void LogControlForm::onRequestFinished(Request::Request request)
{

    if(request.type() == Request::Request::getRequestType("AccountsRequest")) {

        if(!request.success())
            CORE->frmMain()->overlay()->message(tr("Accounts error"),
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

            CORE->frmMain()->overlay()->hide();

            QTimer::singleShot(250, this, &LogControlForm::sendLogRequest);
        }
    }

    if(request.type() == Request::Request::getRequestType("LogsRequest")) {
        if(!request.success()) {
            CORE->frmMain()->overlay()->message(tr("Logs error"),
                              request.lastError(), ":/img/warning.png");
        } else {
            //m_ui->lstLog->clear();
            QList<Model::LogModel> logs = request.getModels<Model::LogModel>();
            m_ui->lstLog->setRowCount(0);
            if(logs.count()) {
                m_ui->lstLog->setRowCount(logs.count());
                int i = 0;
                foreach(auto log, logs) {
                    QTableWidgetItem* icon = new QTableWidgetItem();
                    icon->setIcon(QIcon(":/img/priority_"+QString::number(log.priority())+".png"));

                    // ID
                    m_ui->lstLog->setItem(i, 0, new QTableWidgetItem(QString::number(log.id())));
                    // ICON
                    m_ui->lstLog->setItem(i, 1, icon);
                    // Date
                    m_ui->lstLog->setItem(i, 2, new QTableWidgetItem(log.created().date().toString()));
                    // Time
                    m_ui->lstLog->setItem(i, 3, new QTableWidgetItem(log.created().time().toString()));
                    // Account
                    m_ui->lstLog->setItem(i, 4, new QTableWidgetItem(log.account().username()));
                    // Text
                    m_ui->lstLog->setItem(i, 5, new QTableWidgetItem(log.text()));
                    i++;
                }
            }

            QTimer::singleShot(250, this, &LogControlForm::sendLogRequest);
        }
    }

    if(request.type() == Request::Request::getRequestType("LogClearRequest")) {
        if(request.success()) {
            CORE->frmMain()->overlay()->message(tr("Logs cleared"), "", ":/img/success.png");
        } else {
            CORE->frmMain()->overlay()->message(tr("Error clearing logs"), request.lastError(), ":/img/warning.png");
        }
    }
}

} // namespace Form
} // namespace DTF

void DTF::Form::LogControlForm::on_pushButton_clicked()
{
    deleteLater();
}

void DTF::Form::LogControlForm::on_btnClear_clicked()
{
    int result = QMessageBox::question(this, tr("Clear log"),
                          tr("Are you sure you want to delete all log entries?"),
                          QMessageBox::Yes, QMessageBox::No);

    if(result == QMessageBox::Yes) {
        CORE->frmMain()->overlay()->show(tr("Clearing Log"));
        Request::LogClearRequest *request = new Request::LogClearRequest();
        CORE->backend()->request(request);
    }
}

void DTF::Form::LogControlForm::sendLogRequest()
{
    Model::FilterModel filter;

    if(m_ui->chkTextFilter->isChecked()) {
        filter.setText(m_ui->txtTextFilter->text());
    }

    if(m_ui->chkPiority->isChecked()) {
        filter.setPriority(m_ui->txtPriority->text().toInt());
    }

    if(m_ui->chkDateTime->isChecked()) {
        filter.setCreated(m_ui->txtDateTime->dateTime());
    }

    if(m_ui->chkAccount->isChecked() && m_ui->lstAccounts->currentIndex() >= 0) {
        Model::AccountModel account =
                m_ui->lstAccounts->currentData().value<Model::AccountModel>();
        filter.setAccount(account);
    }

    if(m_ui->chkLimit->isChecked()) {
        filter.setLimit(m_ui->txtLimit->text().toInt());
    }

    Request::LogsRequest* request = new Request::LogsRequest(filter);
    CORE->backend()->request(request);
}

void DTF::Form::LogControlForm::sendAccountsRequest()
{
    Request::AccountsRequest* request = new Request::AccountsRequest();
    CORE->backend()->request(request);
}
