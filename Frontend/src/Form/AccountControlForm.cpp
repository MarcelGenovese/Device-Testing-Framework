#include "AccountControlForm.hpp"
#include "ui_AccountControlForm.h"
#include "../Core.hpp"

#include "Request/AccountsRequest.hpp"
#include "Request/RolesRequest.hpp"
#include "Request/AccountAddRequest.hpp"
#include "Request/AccountDeleteRequest.hpp"
#include "Request/AccountSaveRequest.hpp"
#include <QList>
#include "Model/AccountModel.hpp"
#include <QDesktopWidget>

namespace DTF {
namespace Form {

AccountControlForm::AccountControlForm(QWidget *parent) :
    QWidget(parent),
    m_ui(new Ui::AccountControlForm),
    m_overlay(this)
{
    m_ui->setupUi(this);
    setAttribute(Qt::WA_DeleteOnClose);

    connect(CORE->backend(), &Backend::requestCompleted,
            this, &AccountControlForm::onRequestFinished);

    QTimer::singleShot(0, this, &AccountControlForm::sendRolesRequest);


    // Center window to desktop
    this->move(QApplication::desktop()->availableGeometry().center()
                 - this->rect().center());
}

AccountControlForm::~AccountControlForm()
{
    delete m_ui;
}

void AccountControlForm::onRequestFinished(Request::Request request)
{
    if(request.type() == Request::Request::getRequestType("AccountsRequest")) {
        processAccountsRequest(request);
    }

    if(request.type() == Request::Request::getRequestType("RolesRequest")) {
        processRolesRequest(request);
    }

    if(request.type() == Request::Request::getRequestType("AccountAddRequest")) {
        if(!request.success())
            CORE->frmMain()->overlay()->message("Error adding account", request.lastError(), ":/img/warning.png");
            else
                CORE->frmMain()->overlay()->message("Account added", "", ":/img/success.png");

        return;
    }

    if(request.type() == Request::Request::getRequestType("AccountDeleteRequest")) {
        if(!request.success())
            CORE->frmMain()->overlay()->message("Error deleting account", request.lastError(), ":/img/warning.png");
            else
                CORE->frmMain()->overlay()->message("Account deleted", "", ":/img/success.png");

        return;
    }

    if(request.type() == Request::Request::getRequestType("AccountSaveRequest")) {
        if(!request.success())
            CORE->frmMain()->overlay()->message("Error saving account", request.lastError(), ":/img/warning.png");
        else
            CORE->frmMain()->overlay()->message("Account saved", "", ":/img/success.png");

        return;
    }
}

void AccountControlForm::processAccountsRequest(
        Request::Request &request)
{
    m_lockEdit = true;

    if(!request.success()) {
        CORE->frmMain()->overlay()->message("Error loading accounts", request.lastError(), ":/img/warning.png");
        //QTimer::singleShot(250, this, &AccountControlForm::sendAccountsRequest);
        deleteLater();
        return;
    }

    QString currentSelected;

    if(m_ui->lstAccounts->currentIndex().isValid())
        currentSelected = m_ui->lstAccounts->currentItem()->text();

    bool currentHasFocus = m_ui->lstAccounts->hasFocus();

    m_ui->lstAccounts->clear();
    foreach(auto account, request.getModels<Model::AccountModel>()) {
        QListWidgetItem *item = new QListWidgetItem();
        QVariant data;
        data.setValue(account);
        item->setText(account.username());
        item->setData(Qt::UserRole, data);
        m_ui->lstAccounts->addItem(item);
    }


    if(!currentSelected.isEmpty()) {
        QList<QListWidgetItem*> items;
        items = m_ui->lstAccounts->findItems(currentSelected, Qt::MatchExactly);
        if(items.count() && items[0] && items[0]->text() == currentSelected) {
            m_ui->lstAccounts->setCurrentItem(items[0]);
        }
    } else  if(m_ui->lstAccounts->count()) {
        m_ui->lstAccounts->setCurrentRow(0);
        m_ui->btnRemove->setEnabled(true);
    } else {
        m_ui->lstAccounts->clearSelection();
        m_ui->lstAccounts->clearFocus();
        m_ui->btnRemove->setEnabled(false);
    }

    if(currentHasFocus) {
        m_ui->lstAccounts->setFocus();
    }

    QTimer::singleShot(1000, this, &AccountControlForm::sendAccountsRequest);

    m_lockEdit = false;

    if(m_firstLoad && m_ui->lstAccounts->currentItem()) {
        on_lstAccounts_itemSelectionChanged();
    }

    if(m_firstLoad) {
        m_firstLoad = false;
        CORE->frmMain()->overlay()->hide();
    }

}

void AccountControlForm::processRolesRequest(Request::Request &request)
{
    if(!request.success()) {
        CORE->frmMain()->overlay()->message("Error loading roles", request.lastError(), ":/img/warning.png");
        deleteLater();
        return;
    }

    // Add roles into dropdown
    m_ui->lstGroup->clear();
    QList<Model::RoleModel> roles =  request.getModels<Model::RoleModel>();
    Model::RoleModel role;
    foreach(role, roles) {
        QVariant roleData;
        roleData.setValue(role);
        m_ui->lstGroup->addItem(role.name(), roleData);
    }

    QTimer::singleShot(0, this, &AccountControlForm::sendAccountsRequest);
}

void AccountControlForm::sendAccountsRequest()
{
    if(m_firstLoad) {
       CORE->frmMain()->overlay()->show(tr("Loading accounts"));
    }
    CORE->backend()->request(new Request::AccountsRequest());
}

void AccountControlForm::sendRolesRequest()
{
    if(m_firstLoad) {
       CORE->frmMain()->overlay()->show(tr("Loading roles"));
    }
    CORE->backend()->request(new Request::RolesRequest());
}

void AccountControlForm::sendAccountSaveRequest()
{
    CORE->frmMain()->overlay()->show(tr("Saving account"));

    Model::AccountModel account =
            m_ui->lstAccounts->currentItem()
            ->data(Qt::UserRole).value<Model::AccountModel>();

    account.setUsername(m_ui->txtUsername->text());
    account.setFirstName(m_ui->txtFirstName->text());
    account.setLastName(m_ui->txtLastName->text());
    account.setRole(m_ui->lstGroup->currentData().value<Model::RoleModel>());
    account.setInitials(m_ui->txtInitials->text());

    if(!m_ui->txtPassword->text().isEmpty()) {
        account.setPasswordByCleartext(m_ui->txtPassword->text());
    } else
        account.setPassword("");

    Request::AccountSaveRequest* request =
            new Request::AccountSaveRequest(account);

    CORE->backend()->request(request);
}

void AccountControlForm::sendAccountDeleteRequest()
{
    CORE->frmMain()->overlay()->show(tr("Deleting account"));

    Model::AccountModel account =
            m_ui->lstAccounts->currentItem()
            ->data(Qt::UserRole).value<Model::AccountModel>();

    m_ui->lstAccounts->clear();
    on_toolButton_2_clicked();

    Request::AccountDeleteRequest* request =
            new Request::AccountDeleteRequest(account);
    CORE->backend()->request(request);
}

void AccountControlForm::sendAccountAddRequest()
{
    CORE->frmMain()->overlay()->show(tr("Adding account"));

    Model::AccountModel account;

    account.setUsername(m_ui->txtUsername->text());
    account.setFirstName(m_ui->txtFirstName->text());
    account.setLastName(m_ui->txtLastName->text());
    account.setRole(m_ui->lstGroup->currentData().value<Model::RoleModel>());
    account.setInitials(m_ui->txtInitials->text());
    account.setPasswordByCleartext(m_ui->txtPassword->text());

    Request::AccountAddRequest* request =
            new Request::AccountAddRequest(account);

    CORE->backend()->request(request);
}

void AccountControlForm::on_lstAccounts_itemSelectionChanged()
{
    if(!m_lockEdit) {
        QListWidgetItem *current = m_ui->lstAccounts->currentItem();

        if(!current)
            return;

        Model::AccountModel account =
                current->data(Qt::UserRole).value<Model::AccountModel>();

        m_ui->txtUsername->setText(account.username());
        m_ui->txtFirstName->setText(account.firstName());
        m_ui->txtLastName->setText(account.lastName());
        m_ui->txtInitials->setText(account.initials());
        m_ui->txtPassword->setText("");
        m_ui->txtCreated->setText(account.created().toString());
        m_ui->txtLastLogin->setText(account.lastLogin().toString());
        m_ui->txtUsername->setEnabled(false);
        m_ui->lstGroup->setCurrentText(account.role().name());

        if(account.id()) {
            m_ui->btnSave->setEnabled(true);
            m_ui->btnRemove->setEnabled(true);
        } else {
            m_ui->btnSave->setEnabled(false);
            m_ui->btnRemove->setEnabled(false);
        }
    }
}

void AccountControlForm::on_btnCancel_clicked()
{
    this->deleteLater();
}

} // namespace Form
} // namespace DTF

void DTF::Form::AccountControlForm::on_btnRemove_clicked()
{
    sendAccountDeleteRequest();
}

void DTF::Form::AccountControlForm::on_btnSave_clicked()
{
    if(m_ui->btnSave->text() == tr("Add"))
        sendAccountAddRequest();
    else
        sendAccountSaveRequest();
}

void DTF::Form::AccountControlForm::on_toolButton_2_clicked()
{
    m_ui->txtUsername->setText("");
    m_ui->txtFirstName->setText("");
    m_ui->txtLastName->setText("");
    m_ui->txtInitials->setText("");
    m_ui->txtPassword->setText("");
    m_ui->txtCreated->setText("");
    m_ui->txtLastLogin->setText("");
    m_ui->txtUsername->setEnabled(true);
}

void DTF::Form::AccountControlForm::on_txtUsername_textChanged(const QString &arg1)
{
    Q_UNUSED(arg1)

    if(m_ui->txtUsername->text().isEmpty()) {
        m_ui->btnSave->setEnabled(false);
        return;
    }

    m_ui->btnSave->setText(tr("Add"));
    m_ui->btnSave->setIcon(QIcon(":/img/add_16x16.png"));

    m_ui->btnSave->setEnabled(true);

    for(int i = 0; i < m_ui->lstAccounts->count(); i++) {
        if(m_ui->lstAccounts->item(i)->text() == m_ui->txtUsername->text()) {
            m_ui->btnSave->setText(tr("Save"));
            m_ui->btnSave->setIcon(QIcon(":/img/save_16x16.png"));
            return;
        } else {
            m_ui->btnSave->setText(tr("Add"));
            m_ui->btnSave->setIcon(QIcon(":/img/add_16x16.png"));
        }
     }
}
