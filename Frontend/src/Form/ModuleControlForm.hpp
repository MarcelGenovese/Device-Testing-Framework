#ifndef MODULECONTROLFORM_HPP
#define MODULECONTROLFORM_HPP

#include <QWidget>

namespace Ui {
class ModuleControlForm;
}

class ModuleControlForm : public QWidget
{
    Q_OBJECT

public:
    explicit ModuleControlForm(QWidget *parent = 0);
    ~ModuleControlForm();

private:
    Ui::ModuleControlForm *ui;
};

#endif // MODULECONTROLFORM_HPP
