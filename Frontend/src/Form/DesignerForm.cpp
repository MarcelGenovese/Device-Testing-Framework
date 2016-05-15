#include "DesignerForm.hpp"
#include "ui_DesignerForm.h"

namespace DTF {
namespace Form {

QMap<quint32, DesignerForm*> DesignerForm::m_instances;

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
        show();
    }
}

DesignerForm::~DesignerForm()
{
    if(!this->isHidden())
        m_instances.remove(m_program.id());
    delete ui;
}

} // namespace Form
} // namespace DTF
