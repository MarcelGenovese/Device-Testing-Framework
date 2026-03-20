#include "TemplateControlForm.hpp"
#include "ui_TemplateControlForm.h"

#include "../Core.hpp"
#include "Model/TemplateModel.hpp"
#include "Request/TemplateAddRequest.hpp"
#include "Request/TemplateDelRequest.hpp"
#include "Request/TemplateSavRequest.hpp"
#include "Request/TemplatesRequest.hpp"
#include <QList>
#include <QDesktopWidget>
#include "HtmlDesignerForm.hpp"

namespace DTF {
namespace Form {

void TemplateControlForm::on_lstTemplates_itemSelectionChanged()
{
    if(!m_lockEdit) {
        QListWidgetItem *current = m_ui->lstTemplates->currentItem();

        if(!current)
            return;

        Model::TemplateModel Template =
                current->data(Qt::UserRole).value<Model::TemplateModel>();

        m_ui->txtTitle->setText(Template.name());
        m_ui->txtAuthor->setText(Template.account().username());
        m_ui->txtVersion->setText(Template.version());
        m_ui->txtCreated->setText(Template.created().toString());
        m_ui->txtModified->setText(Template.modified().toString());
        m_ui->txtTitle->setEnabled(false);

        if(Template.id()) {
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

void TemplateControlForm::processTemplatesRequest(
        Request::Request &request)
{
    m_lockEdit = true;

    if(!request.success()) {
        CORE->frmMain()->overlay()->message("Error loading Templates", request.lastError(), ":/img/warning.png");
        //QTimer::singleShot(250, this, &AccountControlForm::sendAccountsRequest);
        deleteLater();
        return;
    }

    QString currentSelected;

    if(m_ui->lstTemplates->currentIndex().isValid())
        currentSelected = m_ui->lstTemplates->currentItem()->text();

    bool currentHasFocus = m_ui->lstTemplates->hasFocus();

    m_ui->lstTemplates->clear();
    foreach(auto Template, request.getModels<Model::TemplateModel>()) {
        QListWidgetItem *item = new QListWidgetItem();
        QVariant data;
        data.setValue(Template);
        item->setText(Template.name());
        item->setData(Qt::UserRole, data);
        m_ui->lstTemplates->addItem(item);
    }


    if(!currentSelected.isEmpty()) {
        QList<QListWidgetItem*> items;
        items = m_ui->lstTemplates->findItems(currentSelected, Qt::MatchExactly);
        if(items.count() && items[0] && items[0]->text() == currentSelected) {
            m_ui->lstTemplates->setCurrentItem(items[0]);
        }
    } else if(m_ui->lstTemplates->count()) {
        m_ui->lstTemplates->setCurrentRow(0);
        m_ui->btnRemove->setEnabled(true);
    } else {
        m_ui->lstTemplates->clearSelection();
        m_ui->lstTemplates->clearFocus();
        m_ui->btnRemove->setEnabled(false);
    }

    if(currentHasFocus) {
        m_ui->lstTemplates->setFocus();
    }

    QTimer::singleShot(1000, this, &TemplateControlForm::sendTemplatesRequest);

    m_lockEdit = false;

    if((m_firstLoad && m_ui->lstTemplates->currentItem())) {
        on_lstTemplates_itemSelectionChanged();
    }

    if(m_firstLoad) {
        m_firstLoad = false;
        CORE->frmMain()->overlay()->hide();
    }

}

void TemplateControlForm::onRequestFinished(Request::Request request)
{
    if(request.type() == Request::Request::getRequestType("TemplatesRequest")) {
        processTemplatesRequest(request);
    }

    if(request.type() == Request::Request::getRequestType("TemplateAddRequest")) {
        if(!request.success())
            CORE->frmMain()->overlay()->message("Error adding Template", request.lastError(), ":/img/warning.png");
        else {
            CORE->frmMain()->overlay()->message("Template added", "", ":/img/success.png");
            on_lstTemplates_itemSelectionChanged();
        }

        return;
    }

    if(request.type() == Request::Request::getRequestType("TemplateDelRequest")) {
        if(!request.success())
            CORE->frmMain()->overlay()->message("Error deleting Template", request.lastError(), ":/img/warning.png");
            else
                CORE->frmMain()->overlay()->message("Template deleted", "", ":/img/success.png");

        return;
    }

    if(request.type() == Request::Request::getRequestType("TemplateSavRequest")) {
        if(!request.success())
            CORE->frmMain()->overlay()->message("Error saving Template", request.lastError(), ":/img/warning.png");
        else
            CORE->frmMain()->overlay()->message("Template saved", "", ":/img/success.png");

        return;
    }
}

TemplateControlForm::TemplateControlForm(QWidget *parent) :
    QWidget(parent),
    m_ui(new Ui::TemplateControlForm),
    m_overlay(this)
{
    m_ui->setupUi(this);
    setAttribute(Qt::WA_DeleteOnClose);

    connect(CORE->backend(), &Backend::requestCompleted,
            this, &TemplateControlForm::onRequestFinished);

    QTimer::singleShot(0, this, &TemplateControlForm::sendTemplatesRequest);


    // Center window to desktop
    this->move(QApplication::desktop()->availableGeometry().center()
                 - this->rect().center());
}

TemplateControlForm::~TemplateControlForm()
{
    delete m_ui;
}

void TemplateControlForm::on_pushButton_clicked()
{
    this->deleteLater();
}

void TemplateControlForm::sendTemplatesRequest()
{
    if(m_firstLoad) {
       CORE->frmMain()->overlay()->show(tr("Loading Templates"));
    }
    CORE->backend()->request(new Request::TemplatesRequest());
}

void TemplateControlForm::sendTemplateSavRequest()
{
    CORE->frmMain()->overlay()->show(tr("Saving Template"));

    Model::TemplateModel Template =
            m_ui->lstTemplates->currentItem()
            ->data(Qt::UserRole).value<Model::TemplateModel>();

    Template.setName(m_ui->txtTitle->text());
    Template.setVersion(m_ui->txtVersion->text());

    Request::TemplateSavRequest* request =
            new Request::TemplateSavRequest(Template);

    CORE->backend()->request(request);
}

void TemplateControlForm::sendTemplateDelRequest()
{
    Model::TemplateModel Template =
            m_ui->lstTemplates->currentItem()
            ->data(Qt::UserRole).value<Model::TemplateModel>();

    m_ui->lstTemplates->clear();
    on_toolButton_clicked();

    CORE->frmMain()->overlay()->show(tr("Deleting Template"));

    Request::TemplateDelRequest* request =
            new Request::TemplateDelRequest(Template);
    CORE->backend()->request(request);
}

void TemplateControlForm::sendTemplateAddRequest()
{
    CORE->frmMain()->overlay()->show(tr("Adding Template"));

    Model::TemplateModel Template;

    Template.setName(m_ui->txtTitle->text());
    Template.setVersion(m_ui->txtVersion->text());

    Request::TemplateAddRequest* request =
            new Request::TemplateAddRequest(Template);

    CORE->backend()->request(request);
}


} // namespace Form
} // namespace DTF

void DTF::Form::TemplateControlForm::on_txtTitle_textChanged(const QString &arg1)
{
    Q_UNUSED(arg1)

    if(m_ui->txtTitle->text().isEmpty()) {
        m_ui->btnSave->setEnabled(false);
        return;
    }

    m_ui->btnSave->setEnabled(true);

    m_ui->btnSave->setText(tr("Add"));
    m_ui->btnSave->setIcon(QIcon(":/img/add_16x16.png"));

    for(int i = 0; i < m_ui->lstTemplates->count(); i++) {
        if(m_ui->lstTemplates->item(i)->text() == m_ui->txtTitle->text()) {
            m_ui->btnSave->setText(tr("Save"));
            m_ui->btnSave->setIcon(QIcon(":/img/save_16x16.png"));
            return;
        } else {
            m_ui->btnSave->setText(tr("Add"));
            m_ui->btnSave->setIcon(QIcon(":/img/add_16x16.png"));
        }
     }
}

void DTF::Form::TemplateControlForm::on_toolButton_clicked()
{
    m_ui->txtTitle->setText("");
    m_ui->txtAuthor->setText(CORE->backend()->session().account().username());
    m_ui->txtCreated->setText("");
    m_ui->txtModified->setText("");
    m_ui->txtVersion->setText("1000");
    m_ui->txtTitle->setEnabled(true);
}

void DTF::Form::TemplateControlForm::on_btnSave_clicked()
{
    if(m_ui->btnSave->text() == tr("Add"))
        sendTemplateAddRequest();
    else
        sendTemplateSavRequest();
}

void DTF::Form::TemplateControlForm::on_btnRemove_clicked()
{
    sendTemplateDelRequest();
}

void DTF::Form::TemplateControlForm::on_btnEdit_clicked()
{
    Model::TemplateModel Template =
            m_ui->lstTemplates->currentItem()
            ->data(Qt::UserRole).value<Model::TemplateModel>();

    HtmlDesignerForm *form = new HtmlDesignerForm(Template);

    this->deleteLater();
}

void DTF::Form::TemplateControlForm::on_lstTemplates_doubleClicked(const QModelIndex &index)
{
    on_btnEdit_clicked();
}
