#include "DebugLogForm.hpp"
#include "ui_DebugLogForm.h"
#include "../Core.hpp"
#include "Model/LogModel.hpp"

namespace DTF {
namespace Form {

DebugLogForm::DebugLogForm(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::DebugLogForm)
{
    ui->setupUi(this);

    connect(CORE->backend(), &Backend::requestCompleted, this, &DebugLogForm::requestCompleted);
}

DebugLogForm::~DebugLogForm()
{
    delete ui;
}

void DebugLogForm::requestCompleted(Request::Request request)
{
    if(request.type() == Request::Request::getRequestType("DebugLogRequest")) {
        Model::LogModel log = request.getModel<Model::LogModel>();

        QString prefix = log.text().left(log.text().lastIndexOf("]")+1);
        QString postfix = log.text().right(log.text().length() - log.text().lastIndexOf("]")-1);
        ui->txtDebugLog->appendHtml("<span style=\"color:#666\">" + prefix + "</span>" + postfix);
    }
}

} // namespace Form
} // namespace DTF
