#include "ReportControlForm.hpp"
#include "ui_ReportControlForm.h"

#include "Request/LogsRequest.hpp"
#include "Request/LogClearRequest.hpp"
#include "Request/AccountsRequest.hpp"
#include "Request/ReportsRequest.hpp"
#include "Request/ReportDeleteRequest.hpp"
#include "../Core.hpp"
#include <QMessageBox>
#include "Model/FilterModel.hpp"
#include "Model/AccountModel.hpp"
#include "Model/ReportModel.hpp"
#include <QIcon>
#include <QDesktopWidget>
#include <QDesktopServices>

namespace DTF {
namespace Form {

ReportControlForm::ReportControlForm(QWidget *parent) :
    QWidget(parent),
    m_ui(new Ui::ReportControlForm)
{
    m_ui->setupUi(this);
    m_ui->lstReport->setColumnWidth(0, 40);
    m_ui->lstReport->setColumnWidth(1, 25);
    m_ui->lstReport->setColumnWidth(2, 100);
    m_ui->lstReport->setColumnWidth(3, 80);
    m_ui->lstReport->setColumnWidth(4, 130);
    m_ui->lstReport->setColumnWidth(5, 130);
    m_ui->lstReport->setColumnWidth(6, 120);
    m_ui->lstReport->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_ui->lstReport->setSelectionMode(QAbstractItemView::SingleSelection);

    setAttribute(Qt::WA_DeleteOnClose);

    connect(CORE->backend(), &Backend::requestCompleted,
            this, &ReportControlForm::onRequestFinished);

    CORE->frmMain()->overlay()->show(tr("Loading accounts"));

    m_ui->txtDateTime->setDateTime(QDateTime::currentDateTime());

    QTimer::singleShot(0, this, &ReportControlForm::sendAccountsRequest);


    // Center window to desktop
    this->move(QApplication::desktop()->availableGeometry().center()
                 - this->rect().center());
}

ReportControlForm::~ReportControlForm()
{
    delete m_ui;
}

void ReportControlForm::onRequestFinished(Request::Request request)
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

            QTimer::singleShot(250, this, &ReportControlForm::sendReportRequest);
        }
    }

    if(request.type() == Request::Request::getRequestType("ReportDeleteRequest")) {
        if(request.success()) {
            sendReportRequest();
            CORE->frmMain()->overlay()->message(tr("Report deleted"),
                              request.lastError(), ":/img/success.png");
        } else
            CORE->frmMain()->overlay()->message(tr("Error deleting report"),
                              request.lastError(), ":/img/warning.png");

        return;
    }

    if(request.type() == Request::Request::getRequestType("ReportsRequest")) {
        if(!request.success()) {
            CORE->frmMain()->overlay()->message(tr("Reports error"),
                              request.lastError(), ":/img/warning.png");
        } else {
            //m_ui->lstReport->clear();
            QList<Model::ReportModel> reports = request.getModels<Model::ReportModel>();
            m_ui->lstReport->setRowCount(0);
            if(reports.count()) {
                m_ui->lstReport->setRowCount(reports.count());
                int i = 0;
                foreach(auto report, reports) {
                    QTableWidgetItem* icon = new QTableWidgetItem();

                    if(report.result() == 1)
                        icon->setIcon(QIcon(":/img/priority_3.png"));
                    if(report.result() == 2)
                        icon->setIcon(QIcon(":/img/success_16x16.png"));

                    // ID
                    m_ui->lstReport->setItem(i, 0, new QTableWidgetItem(QString::number(report.id())));
                    // ICON
                    m_ui->lstReport->setItem(i, 1, icon);
                    // Title
                    m_ui->lstReport->setItem(i, 2, new QTableWidgetItem(report.title()));
                    // Serial
                    m_ui->lstReport->setItem(i, 3, new QTableWidgetItem(report.serial()));
                    // Created
                    m_ui->lstReport->setItem(i, 4, new QTableWidgetItem(report.created().date().toString() + " " + report.created().time().toString()));
                    // Finished
                    m_ui->lstReport->setItem(i, 5, new QTableWidgetItem(report.finished().date().toString() + " " + report.finished().time().toString()));
                    // Account
                    m_ui->lstReport->setItem(i, 6, new QTableWidgetItem(report.account().username()));
                    i++;
                }
            }

            QTimer::singleShot(300000, this, &ReportControlForm::sendReportRequest);
        }
    }
}

} // namespace Form
} // namespace DTF

void DTF::Form::ReportControlForm::on_pushButton_clicked()
{
    deleteLater();
}


void DTF::Form::ReportControlForm::sendReportRequest()
{
    Model::FilterModel filter;

    if(m_ui->chkTextFilter->isChecked()) {
        filter.setText(m_ui->txtTextFilter->text());
    }

    if(m_ui->chkPiority->isChecked()) {
        // Implement filter by result here
        if(m_ui->btnFail->isChecked()) filter.setPriority(1);
        if(m_ui->btnPass->isChecked()) filter.setPriority(2);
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

    Request::ReportsRequest* request = new Request::ReportsRequest(filter);
    CORE->backend()->request(request);
}

void DTF::Form::ReportControlForm::sendAccountsRequest()
{
    Request::AccountsRequest* request = new Request::AccountsRequest();
    CORE->backend()->request(request);
}

void DTF::Form::ReportControlForm::on_chkTextFilter_clicked()
{
    //if(m_ui->chkTextFilter->isChecked())
        sendReportRequest();
}

void DTF::Form::ReportControlForm::on_chkPiority_clicked()
{
    //if(m_ui->chkPiority->isChecked())
        sendReportRequest();
}

void DTF::Form::ReportControlForm::on_chkDateTime_clicked()
{
    //if(m_ui->chkDateTime->isChecked())
        sendReportRequest();
}

void DTF::Form::ReportControlForm::on_chkAccount_clicked()
{
    //if(m_ui->chkAccount->isChecked())
        sendReportRequest();
}

void DTF::Form::ReportControlForm::on_chkLimit_clicked()
{
    //if(m_ui->chkLimit->isChecked())
        sendReportRequest();
}

void DTF::Form::ReportControlForm::on_txtTextFilter_textChanged(const QString &arg1)
{
    if(m_ui->chkTextFilter->isChecked())
        sendReportRequest();
}

void DTF::Form::ReportControlForm::on_btnPass_clicked()
{
    if(m_ui->chkPiority->isChecked())
        sendReportRequest();
}

void DTF::Form::ReportControlForm::on_txtDateTime_timeChanged(const QTime &time)
{
    if(m_ui->chkDateTime->isChecked())
        sendReportRequest();
}

void DTF::Form::ReportControlForm::on_lstAccounts_currentTextChanged(const QString &arg1)
{
    if(m_ui->chkAccount->isChecked())
        sendReportRequest();
}

void DTF::Form::ReportControlForm::on_txtLimit_valueChanged(int arg1)
{
    if(m_ui->chkLimit->isChecked())
        sendReportRequest();
}

void DTF::Form::ReportControlForm::on_btnFail_clicked()
{
    if(m_ui->chkPiority->isChecked())
        sendReportRequest();
}

void DTF::Form::ReportControlForm::on_btnClear_clicked()
{
    Model::ReportModel report;
    report.setId(m_ui->lstReport->item(m_ui->lstReport->currentRow(), 0)->text().toUInt());
    Request::ReportDeleteRequest *request = new Request::ReportDeleteRequest(report);
    CORE->backend()->request(request);
}

void DTF::Form::ReportControlForm::on_toolButton_2_clicked()
{
    sendReportRequest();
}

void DTF::Form::ReportControlForm::on_toolButton_clicked()
{
    quint32 id = m_ui->lstReport->item(m_ui->lstReport->currentRow(), 0)->text().toUInt();
    QString url = "http://" + CORE->backend()->currentHost()->host() + "/report/" + QString::number(id);
    QDesktopServices::openUrl(url);
}

void DTF::Form::ReportControlForm::on_lstReport_doubleClicked(const QModelIndex &index)
{
    on_toolButton_clicked();
}

void DTF::Form::ReportControlForm::on_lstReport_currentItemChanged(QTableWidgetItem *current, QTableWidgetItem *previous)
{
    if(current) {
        m_ui->btnClear->setEnabled(true);
        m_ui->toolButton->setEnabled(true);
    } else {
        m_ui->btnClear->setEnabled(false);
        m_ui->toolButton->setEnabled(false);
    }
}
