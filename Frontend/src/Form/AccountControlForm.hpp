#ifndef ACCOUNTCONTROLFORM_HPP
#define ACCOUNTCONTROLFORM_HPP

#include <QWidget>

namespace Ui {
class AccountControlForm;
}

class AccountControlForm : public QWidget
{
    Q_OBJECT

public:
    explicit AccountControlForm(QWidget *parent = 0);
    ~AccountControlForm();

private slots:
    void on_pushButton_2_clicked();

private:
    Ui::AccountControlForm *ui;
};

#endif // ACCOUNTCONTROLFORM_HPP
