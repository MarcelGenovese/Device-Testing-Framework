#include "ScriptExceptionForm.hpp"
#include "ui_ScriptExceptionForm.h"
#include <QDesktopWidget>

namespace DTF {
namespace Form {

ScriptExceptionForm::ScriptExceptionForm(Model::UncaughtExceptionModel &model, QWidget *parent) :
    QWidget(parent),
    ui(new Ui::ScriptExceptionForm)
{
    ui->setupUi(this);

    setWindowFlags(Qt::WindowStaysOnTopHint);

    this->move(QApplication::desktop()->availableGeometry().center()
                 - this->rect().center());

    QString message =  "In script <b>" + model.program().name() + "</b><br/>" + model.text() + " on line " + QString::number(model.line());
    if(model.backtrace().length())
        message += "<br/><br/>Backtrace:";

    foreach(auto text, model.backtrace()) {
        message += "<br/>" + text;
    }

    ui->txtMessage->setStyleSheet("color: red;");
    ui->txtMessage->setHtml(message);
}

ScriptExceptionForm::~ScriptExceptionForm()
{
    delete ui;
}

} // namespace Form
} // namespace DTF

void DTF::Form::ScriptExceptionForm::on_btnCancel_clicked()
{
    deleteLater();
}
