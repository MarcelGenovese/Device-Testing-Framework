#include "LogControlForm.hpp"
#include "ui_LogControlForm.h"

#include "Request/LogsRequest.hpp"

namespace DTF {
namespace Form {

LogControlForm::LogControlForm(QWidget *parent) :
    QWidget(parent),
    m_ui(new Ui::LogControlForm)
{
    m_ui->setupUi(this);
    m_ui->lstLog->setColumnWidth(0, 25);
    m_ui->lstLog->setColumnWidth(1, 25);
    m_ui->lstLog->setColumnWidth(2, 50);
    m_ui->lstLog->setColumnWidth(3, 50);
    m_ui->lstLog->setColumnWidth(4, 75);
    m_ui->lstLog->setColumnWidth(5, 300);
}

LogControlForm::~LogControlForm()
{
    delete m_ui;
}

} // namespace Form
} // namespace DTF

void DTF::Form::LogControlForm::on_pushButton_clicked()
{
    deleteLater();
}
