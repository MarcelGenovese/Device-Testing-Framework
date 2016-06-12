#include "HtmlDesignerForm.hpp"
#include "ui_HtmlDesignerForm.h"

namespace DTF {
namespace Form {

HtmlDesignerForm::HtmlDesignerForm(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::HtmlDesignerForm)
{
    ui->setupUi(this);
}

HtmlDesignerForm::~HtmlDesignerForm()
{
    delete ui;
}

} // namespace Form
} // namespace DTF
