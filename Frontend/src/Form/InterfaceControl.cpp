#include "InterfaceControl.hpp"
#include "ui_InterfaceControl.h"

#include "../Core.hpp"
#include "Model/InterfaceModel.hpp"
#include "Request/InterfaceAddRequest.hpp"
#include "Request/InterfaceDelRequest.hpp"
#include "Request/InterfaceSavRequest.hpp"
#include "Request/InterfacesRequest.hpp"
#include <QList>
#include <QDesktopWidget>
#include "DesignerForm.hpp"

namespace DTF {
namespace Form {

void InterfaceControl::on_lstInterfaces_itemSelectionChanged()
{
    if(!m_lockEdit) {
        QListWidgetItem *current = m_ui->lstInterfaces->currentItem();

        if(!current)
            return;

        Model::InterfaceModel iface =
                current->data(Qt::UserRole).value<Model::InterfaceModel>();

        m_ui->txtTitle->setText(iface.title());
        m_ui->txtAuthor->setText(iface.account().username());
        m_ui->txtVersion->setText(iface.version());
        m_ui->txtCreated->setText(iface.created().toString());
        m_ui->txtModified->setText(iface.modified().toString());
        m_ui->txtTitle->setEnabled(false);

        if(iface.id()) {
            m_ui->btnSave->setEnabled(true);
            m_ui->btnRemove->setEnabled(true);
            m_ui->btnEdit->setEnabled(true);
        } else {
            m_ui->btnSave->setEnabled(false);
            m_ui->btnRemove->setEnabled(false);
            m_ui->btnEdit->setEnabled(false);
        }
    }
}

void InterfaceControl::processInterfacesRequest(
        Request::Request &request)
{
    m_lockEdit = true;

    if(!request.success()) {
        CORE->frmMain()->overlay()->message("Error loading Interfaces", request.lastError(), ":/img/warning.png");
        //QTimer::singleShot(250, this, &AccountControlForm::sendAccountsRequest);
        deleteLater();
        return;
    }

    QString currentSelected;

    if(m_ui->lstInterfaces->currentIndex().isValid())
        currentSelected = m_ui->lstInterfaces->currentItem()->text();

    bool currentHasFocus = m_ui->lstInterfaces->hasFocus();

    m_ui->lstInterfaces->clear();
    foreach(auto iface, request.getModels<Model::InterfaceModel>()) {
        QListWidgetItem *item = new QListWidgetItem();
        QVariant data;
        data.setValue(iface);
        item->setText(iface.title());
        item->setData(Qt::UserRole, data);
        m_ui->lstInterfaces->addItem(item);
    }


    if(!currentSelected.isEmpty()) {
        QList<QListWidgetItem*> items;
        items = m_ui->lstInterfaces->findItems(currentSelected, Qt::MatchExactly);
        if(items.count() && items[0] && items[0]->text() == currentSelected) {
            m_ui->lstInterfaces->setCurrentItem(items[0]);
        }
    } else if(m_ui->lstInterfaces->count()) {
        m_ui->lstInterfaces->setCurrentRow(0);
        m_ui->btnRemove->setEnabled(true);
    } else {
        m_ui->lstInterfaces->clearSelection();
        m_ui->lstInterfaces->clearFocus();
        m_ui->btnRemove->setEnabled(false);
    }

    if(currentHasFocus) {
        m_ui->lstInterfaces->setFocus();
    }

    QTimer::singleShot(1000, this, &InterfaceControl::sendInterfacesRequest);

    m_lockEdit = false;

    if((m_firstLoad && m_ui->lstInterfaces->currentItem())) {
        on_lstInterfaces_itemSelectionChanged();
    }

    if(m_firstLoad) {
        m_firstLoad = false;
        CORE->frmMain()->overlay()->hide();
    }

}

void InterfaceControl::onRequestFinished(Request::Request request)
{
    if(request.type() == Request::Request::getRequestType("InterfacesRequest")) {
        processInterfacesRequest(request);
    }

    if(request.type() == Request::Request::getRequestType("InterfaceAddRequest")) {
        if(!request.success())
            CORE->frmMain()->overlay()->message("Error adding Interface", request.lastError(), ":/img/warning.png");
        else {
            CORE->frmMain()->overlay()->message("Interface added", "", ":/img/success.png");
            on_lstInterfaces_itemSelectionChanged();
        }

        return;
    }

    if(request.type() == Request::Request::getRequestType("InterfaceDelRequest")) {
        if(!request.success())
            CORE->frmMain()->overlay()->message("Error deleting Interface", request.lastError(), ":/img/warning.png");
            else
                CORE->frmMain()->overlay()->message("Interface deleted", "", ":/img/success.png");

        return;
    }

    if(request.type() == Request::Request::getRequestType("InterfaceSavRequest")) {
        if(!request.success())
            CORE->frmMain()->overlay()->message("Error saving Interface", request.lastError(), ":/img/warning.png");
        else
            CORE->frmMain()->overlay()->message("Interface saved", "", ":/img/success.png");

        return;
    }
}

InterfaceControl::InterfaceControl(QWidget *parent) :
    QWidget(parent),
    m_ui(new Ui::InterfaceControl),
    m_overlay(this)
{
    m_ui->setupUi(this);
    setAttribute(Qt::WA_DeleteOnClose);

    connect(CORE->backend(), &Backend::requestCompleted,
            this, &InterfaceControl::onRequestFinished);

    QTimer::singleShot(0, this, &InterfaceControl::sendInterfacesRequest);


    // Center window to desktop
    this->move(QApplication::desktop()->availableGeometry().center()
                 - this->rect().center());
}

InterfaceControl::~InterfaceControl()
{
    delete m_ui;
}

void InterfaceControl::on_pushButton_clicked()
{
    this->deleteLater();
}

void InterfaceControl::sendInterfacesRequest()
{
    if(m_firstLoad) {
       CORE->frmMain()->overlay()->show(tr("Loading Interfaces"));
    }
    CORE->backend()->request(new Request::InterfacesRequest());
}

void InterfaceControl::sendInterfaceSavRequest()
{
    CORE->frmMain()->overlay()->show(tr("Saving Interface"));

    Model::InterfaceModel iface =
            m_ui->lstInterfaces->currentItem()
            ->data(Qt::UserRole).value<Model::InterfaceModel>();

    iface.setTitle(m_ui->txtTitle->text());
    iface.setVersion(m_ui->txtVersion->text());

    Request::InterfaceSavRequest* request =
            new Request::InterfaceSavRequest(iface);

    CORE->backend()->request(request);
}

void InterfaceControl::sendInterfaceDelRequest()
{
    Model::InterfaceModel iface =
            m_ui->lstInterfaces->currentItem()
            ->data(Qt::UserRole).value<Model::InterfaceModel>();

    m_ui->lstInterfaces->clear();
    on_toolButton_clicked();

    CORE->frmMain()->overlay()->show(tr("Deleting Interface"));

    Request::InterfaceDelRequest* request =
            new Request::InterfaceDelRequest(iface);
    CORE->backend()->request(request);
}

void InterfaceControl::sendInterfaceAddRequest()
{
    CORE->frmMain()->overlay()->show(tr("Adding Interface"));

    Model::InterfaceModel iface;

    iface.setTitle(m_ui->txtTitle->text());
    iface.setVersion(m_ui->txtVersion->text());

    Request::InterfaceAddRequest* request =
            new Request::InterfaceAddRequest(iface);

    CORE->backend()->request(request);
}


} // namespace Form
} // namespace DTF

void DTF::Form::InterfaceControl::on_txtTitle_textChanged(const QString &arg1)
{
    Q_UNUSED(arg1)

    if(m_ui->txtTitle->text().isEmpty()) {
        m_ui->btnSave->setEnabled(false);
        return;
    }

    m_ui->btnSave->setEnabled(true);

    m_ui->btnSave->setText(tr("Add"));
    m_ui->btnSave->setIcon(QIcon(":/img/add_16x16.png"));

    for(int i = 0; i < m_ui->lstInterfaces->count(); i++) {
        if(m_ui->lstInterfaces->item(i)->text() == m_ui->txtTitle->text()) {
            m_ui->btnSave->setText(tr("Save"));
            m_ui->btnSave->setIcon(QIcon(":/img/save_16x16.png"));
            return;
        } else {
            m_ui->btnSave->setText(tr("Add"));
            m_ui->btnSave->setIcon(QIcon(":/img/add_16x16.png"));
        }
     }
}

void DTF::Form::InterfaceControl::on_toolButton_clicked()
{
    m_ui->txtTitle->setText("");
    m_ui->txtAuthor->setText(CORE->backend()->session().account().username());
    m_ui->txtCreated->setText("");
    m_ui->txtModified->setText("");
    m_ui->txtVersion->setText("1000");
    m_ui->txtTitle->setEnabled(true);
}

void DTF::Form::InterfaceControl::on_btnSave_clicked()
{
    if(m_ui->btnSave->text() == tr("Add"))
        sendInterfaceAddRequest();
    else
        sendInterfaceSavRequest();
}

void DTF::Form::InterfaceControl::on_btnRemove_clicked()
{
    sendInterfaceDelRequest();
}

void DTF::Form::InterfaceControl::on_btnEdit_clicked()
{
    Model::InterfaceModel iface =
            m_ui->lstInterfaces->currentItem()
            ->data(Qt::UserRole).value<Model::InterfaceModel>();

    DesignerForm *form = new DesignerForm(iface);

    this->deleteLater();
}

void DTF::Form::InterfaceControl::on_lstInterfaces_doubleClicked(const QModelIndex &index)
{
    on_btnEdit_clicked();
}
