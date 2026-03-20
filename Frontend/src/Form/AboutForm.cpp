#include "AboutForm.hpp"
#include "ui_AboutForm.h"
#include <QDesktopServices>
#include <QUrl>
#include <QApplication>
#include <QDesktopWidget>

AboutForm::AboutForm(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::AboutForm)
{
    ui->setupUi(this);

    // Center window to desktop
    this->move(QApplication::desktop()->availableGeometry().center()
                 - this->rect().center());

    ui->txtVersion->setText(GIT_VERSION);
}

AboutForm::~AboutForm()
{
    delete ui;
}

void AboutForm::on_label_3_linkActivated(const QString &link)
{
    QDesktopServices::openUrl(QUrl(link));
}

void AboutForm::on_label_4_linkActivated(const QString &link)
{
    QDesktopServices::openUrl(QUrl(link));
}
