#include "HtmlDesignerForm.hpp"
#include "ui_HtmlDesignerForm.h"
#include "Request/TemplateCodeRequest.hpp"
#include "Request/TemplateCodeSaveRequest.hpp"
#include "Model/TemplateModel.hpp"
#include "Model/InterfaceModel.hpp"
#include "../Backend.hpp"
#include "../Core.hpp"

namespace DTF {
namespace Form {

QMap<quint32, HtmlDesignerForm*> HtmlDesignerForm::m_instances;

HtmlDesignerForm::HtmlDesignerForm(Model::TemplateModel tpl, QWidget *parent) :
    QWidget(parent),
    ui(new Ui::HtmlDesignerForm),
    m_tpl(tpl)
{
    if(m_instances[tpl.id()]) {
        m_instances[tpl.id()]->show();
        m_instances[tpl.id()]->setFocus();
        this->deleteLater();
        this->hide();
    } else {
        setWindowFlags(Qt::WindowStaysOnTopHint);
        m_instances[tpl.id()] = this;
        ui->setupUi(this);
        this->setWindowTitle(tr("Editor") + ": " + tpl.name());
        show();
        highlighter = new MG::Qt::HtmlHighlighter(txtCode.document());
        connect(CORE->backend(), &Backend::requestCompleted,
                this, &HtmlDesignerForm::onRequestFinished);
        Request::TemplateCodeRequest *request = new Request::TemplateCodeRequest(tpl);
        CORE->backend()->request(request);

        QFont font;
        font.setFamily("Courier");
        font.setStyleHint(QFont::Monospace);
        font.setFixedPitch(true);
        font.setPointSize(10);
        txtCode.setFont(font);
        QFontMetrics metrics(font);
        txtCode.setTabStopWidth(4 * metrics.width(' '));

        connect(&txtCode, &MG::Qt::CodeEditor::undoAvailable, this, &HtmlDesignerForm::txtCode_undoAvailable);
        connect(&txtCode, &MG::Qt::CodeEditor::redoAvailable, this, &HtmlDesignerForm::txtCode_redoAvailable);
        connect(&txtCode, &MG::Qt::CodeEditor::copyAvailable, this, &HtmlDesignerForm::txtCode_copyAvailable);
        connect(&txtCode, &MG::Qt::CodeEditor::textChanged,   this, &HtmlDesignerForm::txtCode_textChanged);

        txtCode.setStyleSheet("background-color: black; color: white;");

        ui->content->addWidget(&txtCode);
    }
}

HtmlDesignerForm::~HtmlDesignerForm()
{
    if(!this->isHidden()) {
        m_instances.remove(m_tpl.id());
    }
    delete ui;
}

void HtmlDesignerForm::onRequestFinished(Request::Request request)
{
    if(request.type() == Request::Request::getRequestType("TemplateCodeRequest")) {
        if(request.success()) {
            Model::TemplateModel tpl = request.getModel<Model::TemplateModel>();
            if(m_tpl.id() == tpl.id())
                txtCode.setPlainText(tpl.code());
        } else {
            qDebug() << "Error loading tpl code.";
        }
    }
}

void HtmlDesignerForm::closeAll()
{
    foreach(auto instance, m_instances) {
        instance->deleteLater();
    }
}

} // namespace Form
} // namespace DTF

void DTF::Form::HtmlDesignerForm::on_btnCancel_clicked()
{
    disconnect(&txtCode, &MG::Qt::CodeEditor::undoAvailable, this, &HtmlDesignerForm::txtCode_undoAvailable);
    disconnect(&txtCode, &MG::Qt::CodeEditor::redoAvailable, this, &HtmlDesignerForm::txtCode_redoAvailable);
    disconnect(&txtCode, &MG::Qt::CodeEditor::copyAvailable, this, &HtmlDesignerForm::txtCode_copyAvailable);
    disconnect(&txtCode, &MG::Qt::CodeEditor::textChanged,   this, &HtmlDesignerForm::txtCode_textChanged);

    deleteLater();
}

void DTF::Form::HtmlDesignerForm::txtCode_textChanged()
{
    ui->btnSave->setEnabled(true);
}

void DTF::Form::HtmlDesignerForm::on_btnUndo_clicked()
{
    txtCode.undo();
}

void DTF::Form::HtmlDesignerForm::on_btnRedo_clicked()
{
    txtCode.redo();
}

void DTF::Form::HtmlDesignerForm::txtCode_redoAvailable(bool b)
{
    ui->btnRedo->setEnabled(b);
}

void DTF::Form::HtmlDesignerForm::txtCode_undoAvailable(bool b)
{
    ui->btnUndo->setEnabled(b);
}

void DTF::Form::HtmlDesignerForm::on_btnPaste_clicked()
{
    txtCode.paste();
}

void DTF::Form::HtmlDesignerForm::on_btnCopy_clicked()
{
    txtCode.copy();
}

void DTF::Form::HtmlDesignerForm::txtCode_copyAvailable(bool b)
{
    ui->btnCopy->setEnabled(b);
}

void DTF::Form::HtmlDesignerForm::on_btnSave_clicked()
{
    Model::TemplateModel tpl = m_tpl;
    tpl.setCode(txtCode.toPlainText());
    Request::TemplateCodeSaveRequest *request = new Request::TemplateCodeSaveRequest(tpl);
    CORE->backend()->request(request);
}
