#include "DesignerForm.hpp"
#include "ui_DesignerForm.h"
#include "Request/ProgramCodeRequest.hpp"
#include "Request/ProgramCodeSaveRequest.hpp"
#include "Request/InterfaceCodeRequest.hpp"
#include "Request/InterfaceCodeSaveRequest.hpp"
#include "Model/ProgramModel.hpp"
#include "Model/InterfaceModel.hpp"
#include "../Backend.hpp"
#include "../Core.hpp"

namespace DTF {
namespace Form {

QMap<quint32, DesignerForm*> DesignerForm::m_instances;
QMap<quint32, DesignerForm*> DesignerForm::m_instances_iface;

DesignerForm::DesignerForm(Model::ProgramModel program, QWidget *parent) :
    QWidget(parent),
    ui(new Ui::DesignerForm),
    m_program(program)
{
    if(m_instances[program.id()]) {
        m_instances[program.id()]->show();
        m_instances[program.id()]->setFocus();
        this->deleteLater();
        this->hide();
    } else {
        setWindowFlags(Qt::WindowStaysOnTopHint);
        m_instances[program.id()] = this;
        ui->setupUi(this);
        this->setWindowTitle(tr("Editor") + ": " + program.name());
        show();
        highlighter = new MG::Qt::JsHighlighter(txtCode.document());
        connect(CORE->backend(), &Backend::requestCompleted,
                this, &DesignerForm::onRequestFinished);
        Request::ProgramCodeRequest *request = new Request::ProgramCodeRequest(program);
        CORE->backend()->request(request);

        QFont font;
        font.setFamily("Courier");
        font.setStyleHint(QFont::Monospace);
        font.setFixedPitch(true);
        font.setPointSize(10);
        txtCode.setFont(font);
        QFontMetrics metrics(font);
        txtCode.setTabStopWidth(4 * metrics.width(' '));

        connect(&txtCode, &MG::Qt::CodeEditor::undoAvailable, this, &DesignerForm::txtCode_undoAvailable);
        connect(&txtCode, &MG::Qt::CodeEditor::redoAvailable, this, &DesignerForm::txtCode_redoAvailable);
        connect(&txtCode, &MG::Qt::CodeEditor::copyAvailable, this, &DesignerForm::txtCode_copyAvailable);
        connect(&txtCode, &MG::Qt::CodeEditor::textChanged,   this, &DesignerForm::txtCode_textChanged);

        txtCode.setStyleSheet("background-color: black; color: white;");

        ui->content->addWidget(&txtCode);
    }
}

DesignerForm::DesignerForm(Model::InterfaceModel iface, QWidget *parent) :
    QWidget(parent),
    ui(new Ui::DesignerForm),
    m_interface(iface)
{
    if(m_instances_iface[iface.id()]) {
        m_instances_iface[iface.id()]->show();
        m_instances_iface[iface.id()]->setFocus();
        this->deleteLater();
        this->hide();
    } else {
        setWindowFlags(Qt::WindowStaysOnTopHint);
        m_instances_iface[iface.id()] = this;
        ui->setupUi(this);
        this->setWindowTitle(tr("Editor") + ": " + iface.title());
        show();
        highlighter = new MG::Qt::JsHighlighter(txtCode.document());
        connect(CORE->backend(), &Backend::requestCompleted,
                this, &DesignerForm::onRequestFinished);
        Request::InterfaceCodeRequest *request = new Request::InterfaceCodeRequest(iface);
        CORE->backend()->request(request);

        QFont font;
        font.setFamily("Courier");
        font.setStyleHint(QFont::Monospace);
        font.setFixedPitch(true);
        font.setPointSize(10);
        txtCode.setFont(font);
        QFontMetrics metrics(font);
        txtCode.setTabStopWidth(4 * metrics.width(' '));

        connect(&txtCode, &MG::Qt::CodeEditor::undoAvailable, this, &DesignerForm::txtCode_undoAvailable);
        connect(&txtCode, &MG::Qt::CodeEditor::redoAvailable, this, &DesignerForm::txtCode_redoAvailable);
        connect(&txtCode, &MG::Qt::CodeEditor::copyAvailable, this, &DesignerForm::txtCode_copyAvailable);
        connect(&txtCode, &MG::Qt::CodeEditor::textChanged,   this, &DesignerForm::txtCode_textChanged);

        txtCode.setStyleSheet("background-color: black; color: white;");

        ui->content->addWidget(&txtCode);
    }
}

DesignerForm::~DesignerForm()
{
    if(!this->isHidden()) {
        if(m_program.id())
            m_instances.remove(m_program.id());
        if(m_interface.id())
            m_instances_iface.remove(m_interface.id());
    }

    delete ui;
}

void DesignerForm::onRequestFinished(Request::Request request)
{
    if(request.type() == Request::Request::getRequestType("ProgramCodeRequest")) {
        if(request.success()) {
            Model::ProgramModel program = request.getModel<Model::ProgramModel>();
            if(m_program.id() == program.id())
                txtCode.setPlainText(program.code());
        } else {
            qDebug() << "Error loading program code.";
        }
    }

    if(request.type() == Request::Request::getRequestType("InterfaceCodeRequest")) {
        if(request.success()) {
            Model::InterfaceModel iface = request.getModel<Model::InterfaceModel>();
            if(m_interface.id() == iface.id())
                txtCode.setPlainText(iface.code());
        } else {
            qDebug() << "Error loading interface code.";
        }
    }
}

void DesignerForm::closeAll()
{
    foreach(auto instance, m_instances) {
        instance->deleteLater();
    }
}

} // namespace Form
} // namespace DTF

void DTF::Form::DesignerForm::on_btnCancel_clicked()
{
    disconnect(&txtCode, &MG::Qt::CodeEditor::undoAvailable, this, &DesignerForm::txtCode_undoAvailable);
    disconnect(&txtCode, &MG::Qt::CodeEditor::redoAvailable, this, &DesignerForm::txtCode_redoAvailable);
    disconnect(&txtCode, &MG::Qt::CodeEditor::copyAvailable, this, &DesignerForm::txtCode_copyAvailable);
    disconnect(&txtCode, &MG::Qt::CodeEditor::textChanged,   this, &DesignerForm::txtCode_textChanged);

    deleteLater();
}

void DTF::Form::DesignerForm::txtCode_textChanged()
{
    ui->btnSave->setEnabled(true);
    if(m_program.id()) {
        if(txtCode.toPlainText().length()) {
            QScriptSyntaxCheckResult result = QScriptEngine::checkSyntax(txtCode.toPlainText());
            if(result.state() == QScriptSyntaxCheckResult::Valid) {
                ui->btnSave->setEnabled(true);
                ui->lblSyntax->setStyleSheet("color: green; font-weight: bold;");
                ui->lblSyntax->setText(tr("OK"));
            } else {
                ui->btnSave->setEnabled(false);
                ui->lblSyntax->setStyleSheet("color: red; font-weight: bold;");
                ui->lblSyntax->setText(tr("ERROR") +
                                       " " + "Line: " +
                                       QString::number(result.errorLineNumber()) +
                                       " " + "Column: " +
                                       QString::number(result.errorColumnNumber()));
            }
        } else {
            ui->btnSave->setEnabled(false);
        }
    }
}

void DTF::Form::DesignerForm::on_btnUndo_clicked()
{
    txtCode.undo();
}

void DTF::Form::DesignerForm::on_btnRedo_clicked()
{
    txtCode.redo();
}

void DTF::Form::DesignerForm::txtCode_redoAvailable(bool b)
{
    ui->btnRedo->setEnabled(b);
}

void DTF::Form::DesignerForm::txtCode_undoAvailable(bool b)
{
    ui->btnUndo->setEnabled(b);
}

void DTF::Form::DesignerForm::on_btnPaste_clicked()
{
    txtCode.paste();
}

void DTF::Form::DesignerForm::on_btnCopy_clicked()
{
    txtCode.copy();
}

void DTF::Form::DesignerForm::txtCode_copyAvailable(bool b)
{
    ui->btnCopy->setEnabled(b);
}

void DTF::Form::DesignerForm::on_btnSave_clicked()
{
    if(m_program.id()) {
        Model::ProgramModel program = m_program;
        program.setCode(txtCode.toPlainText());
        Request::ProgramCodeSaveRequest *request = new Request::ProgramCodeSaveRequest(program);
        CORE->backend()->request(request);
    }

    if(m_interface.id()) {
        Model::InterfaceModel iface = m_interface;
        iface.setCode(txtCode.toPlainText());
        Request::InterfaceCodeSaveRequest *request = new Request::InterfaceCodeSaveRequest(iface);
        CORE->backend()->request(request);
    }
}
