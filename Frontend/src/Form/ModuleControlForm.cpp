#include "ModuleControlForm.hpp"
#include "ui_ModuleControlForm.h"

#include "../Core.hpp"
#include "Model/ProgramModel.hpp"
#include "Request/ProgramAddRequest.hpp"
#include "Request/ProgramDeleteRequest.hpp"
#include "Request/ProgramSaveRequest.hpp"
#include "Request/ProgramsRequest.hpp"
#include <QList>

namespace DTF {
namespace Form {

ModuleControlForm::ModuleControlForm(QWidget *parent) :
    QWidget(parent),
    m_ui(new Ui::ModuleControlForm),
    m_overlay(this)
{
    m_ui->setupUi(this);
    setAttribute(Qt::WA_DeleteOnClose);

}

ModuleControlForm::~ModuleControlForm()
{
    delete m_ui;
}

} // namespace Form
} // namespace DTF

void DTF::Form::ModuleControlForm::on_pushButton_clicked()
{
    this->deleteLater();
}
