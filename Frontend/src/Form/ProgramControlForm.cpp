#include "ProgramControlForm.hpp"
#include "ui_ProgramControlForm.h"

#include "../Core.hpp"
#include "Model/ProgramModel.hpp"
#include "Request/ProgramAddRequest.hpp"
#include "Request/ProgramDeleteRequest.hpp"
#include "Request/ProgramSaveRequest.hpp"
#include "Request/ProgramsRequest.hpp"
#include <QList>
#include <QDesktopWidget>
#include "DesignerForm.hpp"

namespace DTF {
namespace Form {

void ProgramControlForm::on_lstPrograms_itemSelectionChanged()
{
    if(!m_lockEdit) {
        QListWidgetItem *current = m_ui->lstPrograms->currentItem();

        if(!current)
            return;

        Model::ProgramModel program =
                current->data(Qt::UserRole).value<Model::ProgramModel>();

        m_ui->txtTitle->setText(program.name());
        m_ui->txtDescription->setText(program.text());
        m_ui->txtAuthor->setText(program.account().username());
        m_ui->txtVersion->setText(QString::number(program.version()));
        m_ui->txtCreated->setText(program.created().toString());
        m_ui->txtModified->setText(program.modified().toString());
        m_ui->txtTitle->setEnabled(false);
        m_ui->chkAutoload->setChecked(program.autoload());

        if(program.id()) {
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

void ProgramControlForm::processProgramsRequest(
        Request::Request &request)
{
    m_lockEdit = true;

    if(!request.success()) {
        CORE->frmMain()->overlay()->message("Error loading programs", request.lastError(), ":/img/warning.png");
        //QTimer::singleShot(250, this, &AccountControlForm::sendAccountsRequest);
        deleteLater();
        return;
    }

    QString currentSelected;

    if(m_ui->lstPrograms->currentIndex().isValid())
        currentSelected = m_ui->lstPrograms->currentItem()->text();

    bool currentHasFocus = m_ui->lstPrograms->hasFocus();

    m_ui->lstPrograms->clear();
    foreach(auto program, request.getModels<Model::ProgramModel>()) {
        QListWidgetItem *item = new QListWidgetItem();
        QVariant data;
        data.setValue(program);
        item->setText(program.name());
        item->setData(Qt::UserRole, data);
        m_ui->lstPrograms->addItem(item);
    }


    if(!currentSelected.isEmpty()) {
        QList<QListWidgetItem*> items;
        items = m_ui->lstPrograms->findItems(currentSelected, Qt::MatchExactly);
        if(items.count() && items[0] && items[0]->text() == currentSelected) {
            m_ui->lstPrograms->setCurrentItem(items[0]);
        }
    } else if(m_ui->lstPrograms->count()) {
        m_ui->lstPrograms->setCurrentRow(0);
        m_ui->btnRemove->setEnabled(true);
    } else {
        m_ui->lstPrograms->clearSelection();
        m_ui->lstPrograms->clearFocus();
        m_ui->btnRemove->setEnabled(false);
    }

    if(currentHasFocus) {
        m_ui->lstPrograms->setFocus();
    }

    QTimer::singleShot(1000, this, &ProgramControlForm::sendProgramsRequest);

    m_lockEdit = false;

    if((m_firstLoad && m_ui->lstPrograms->currentItem())) {
        on_lstPrograms_itemSelectionChanged();
    }

    if(m_firstLoad) {
        m_firstLoad = false;
        CORE->frmMain()->overlay()->hide();
    }

}

void ProgramControlForm::onRequestFinished(Request::Request request)
{
    if(request.type() == Request::Request::getRequestType("ProgramsRequest")) {
        processProgramsRequest(request);
    }

    if(request.type() == Request::Request::getRequestType("ProgramAddRequest")) {
        if(!request.success())
            CORE->frmMain()->overlay()->message("Error adding program", request.lastError(), ":/img/warning.png");
        else {
            CORE->frmMain()->overlay()->message("Program added", "", ":/img/success.png");
            on_lstPrograms_itemSelectionChanged();
        }

        return;
    }

    if(request.type() == Request::Request::getRequestType("ProgramDeleteRequest")) {
        if(!request.success())
            CORE->frmMain()->overlay()->message("Error deleting program", request.lastError(), ":/img/warning.png");
            else
                CORE->frmMain()->overlay()->message("Program deleted", "", ":/img/success.png");

        return;
    }

    if(request.type() == Request::Request::getRequestType("ProgramSaveRequest")) {
        if(!request.success())
            CORE->frmMain()->overlay()->message("Error saving program", request.lastError(), ":/img/warning.png");
        else
            CORE->frmMain()->overlay()->message("Program saved", "", ":/img/success.png");

        return;
    }
}

ProgramControlForm::ProgramControlForm(QWidget *parent) :
    QWidget(parent),
    m_ui(new Ui::ProgramControlForm),
    m_overlay(this)
{
    m_ui->setupUi(this);
    setAttribute(Qt::WA_DeleteOnClose);

    connect(CORE->backend(), &Backend::requestCompleted,
            this, &ProgramControlForm::onRequestFinished);

    QTimer::singleShot(0, this, &ProgramControlForm::sendProgramsRequest);


    // Center window to desktop
    this->move(QApplication::desktop()->availableGeometry().center()
                 - this->rect().center());
}

ProgramControlForm::~ProgramControlForm()
{
    delete m_ui;
}

void ProgramControlForm::on_pushButton_clicked()
{
    this->deleteLater();
}

void ProgramControlForm::sendProgramsRequest()
{
    if(m_firstLoad) {
       CORE->frmMain()->overlay()->show(tr("Loading programs"));
    }
    CORE->backend()->request(new Request::ProgramsRequest());
}

void ProgramControlForm::sendProgramSaveRequest()
{
    CORE->frmMain()->overlay()->show(tr("Saving program"));

    Model::ProgramModel program =
            m_ui->lstPrograms->currentItem()
            ->data(Qt::UserRole).value<Model::ProgramModel>();

    program.setName(m_ui->txtTitle->text());
    program.setText(m_ui->txtDescription->text());
    program.setVersion(m_ui->txtVersion->text().toInt());
    program.setAutoload(m_ui->chkAutoload->isChecked());

    Request::ProgramSaveRequest* request =
            new Request::ProgramSaveRequest(program);

    CORE->backend()->request(request);
}

void ProgramControlForm::sendProgramDeleteRequest()
{
    Model::ProgramModel program =
            m_ui->lstPrograms->currentItem()
            ->data(Qt::UserRole).value<Model::ProgramModel>();

    m_ui->lstPrograms->clear();
    on_toolButton_clicked();

    CORE->frmMain()->overlay()->show(tr("Deleting program"));

    Request::ProgramDeleteRequest* request =
            new Request::ProgramDeleteRequest(program);
    CORE->backend()->request(request);
}

void ProgramControlForm::sendProgramAddRequest()
{
    CORE->frmMain()->overlay()->show(tr("Adding program"));

    Model::ProgramModel program;

    program.setName(m_ui->txtTitle->text());
    program.setText(m_ui->txtDescription->text());
    program.setVersion(m_ui->txtVersion->text().toInt());
    program.setAutoload(m_ui->chkAutoload->isChecked());
    program.setProgram();

    Request::ProgramAddRequest* request =
            new Request::ProgramAddRequest(program);

    CORE->backend()->request(request);
}

} // namespace Form
} // namespace DTF

void DTF::Form::ProgramControlForm::on_txtTitle_textChanged(const QString &arg1)
{
    Q_UNUSED(arg1)

    if(m_ui->txtTitle->text().isEmpty()) {
        m_ui->btnSave->setEnabled(false);
        return;
    }

    m_ui->btnSave->setEnabled(true);

    m_ui->btnSave->setText(tr("Add"));
    m_ui->btnSave->setIcon(QIcon(":/img/add_16x16.png"));

    for(int i = 0; i < m_ui->lstPrograms->count(); i++) {
        if(m_ui->lstPrograms->item(i)->text() == m_ui->txtTitle->text()) {
            m_ui->btnSave->setText(tr("Save"));
            m_ui->btnSave->setIcon(QIcon(":/img/save_16x16.png"));
            return;
        } else {
            m_ui->btnSave->setText(tr("Add"));
            m_ui->btnSave->setIcon(QIcon(":/img/add_16x16.png"));
        }
     }
}

void DTF::Form::ProgramControlForm::on_toolButton_clicked()
{
    m_ui->txtTitle->setText("");
    m_ui->txtAuthor->setText(CORE->backend()->session().account().username());
    m_ui->txtCreated->setText("");
    m_ui->txtModified->setText("");
    m_ui->txtVersion->setText("1000");
    m_ui->txtDescription->setText("");
    m_ui->txtTitle->setEnabled(true);
}

void DTF::Form::ProgramControlForm::on_btnSave_clicked()
{
    if(m_ui->btnSave->text() == tr("Add"))
        sendProgramAddRequest();
    else
        sendProgramSaveRequest();
}

void DTF::Form::ProgramControlForm::on_btnRemove_clicked()
{
    sendProgramDeleteRequest();
}

void DTF::Form::ProgramControlForm::on_btnEdit_clicked()
{
    Model::ProgramModel program =
            m_ui->lstPrograms->currentItem()
            ->data(Qt::UserRole).value<Model::ProgramModel>();

    DesignerForm *form = new DesignerForm(program);

    this->deleteLater();
}

void DTF::Form::ProgramControlForm::on_lstPrograms_doubleClicked(const QModelIndex &index)
{
    on_btnEdit_clicked();
}
