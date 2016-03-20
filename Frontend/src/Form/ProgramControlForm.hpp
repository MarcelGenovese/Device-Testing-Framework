#ifndef PROGRAMCONTROLFORM_HPP
#define PROGRAMCONTROLFORM_HPP

#include <QWidget>

namespace Ui {
class ProgramControlForm;
}

class ProgramControlForm : public QWidget
{
    Q_OBJECT

public:
    explicit ProgramControlForm(QWidget *parent = 0);
    ~ProgramControlForm();

private:
    Ui::ProgramControlForm *ui;
};

#endif // PROGRAMCONTROLFORM_HPP
