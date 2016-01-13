#include "AccountControlForm.hpp"
#include "ui_AccountControlForm.h"

AccountControlForm::AccountControlForm(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::AccountControlForm)
{
    ui->setupUi(this);
}

AccountControlForm::~AccountControlForm()
{
    delete ui;
}

void AccountControlForm::on_pushButton_2_clicked()
{
    this->deleteLater();
}
