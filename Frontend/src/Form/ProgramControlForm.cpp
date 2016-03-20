#include "ProgramControlForm.hpp"
#include "ui_ProgramControlForm.h"

ProgramControlForm::ProgramControlForm(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::ProgramControlForm)
{
    ui->setupUi(this);
}

ProgramControlForm::~ProgramControlForm()
{
    delete ui;
}
