#include "ModuleControlForm.hpp"
#include "ui_ModuleControlForm.h"

ModuleControlForm::ModuleControlForm(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::ModuleControlForm)
{
    ui->setupUi(this);
}

ModuleControlForm::~ModuleControlForm()
{
    delete ui;
}
