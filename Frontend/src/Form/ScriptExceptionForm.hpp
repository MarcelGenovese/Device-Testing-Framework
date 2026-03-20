#ifndef DTF_FORM_SCRIPTEXCEPTIONFORM_HPP
#define DTF_FORM_SCRIPTEXCEPTIONFORM_HPP

#include <QWidget>
#include "Model/UncaughtExceptionModel.hpp"

namespace DTF {
namespace Form {

namespace Ui {
class ScriptExceptionForm;
}

class ScriptExceptionForm : public QWidget
{
    Q_OBJECT

public:
    explicit ScriptExceptionForm(Model::UncaughtExceptionModel &model, QWidget *parent = 0);
    ~ScriptExceptionForm();

private slots:
    void on_btnCancel_clicked();

private:
    Ui::ScriptExceptionForm *ui;
};


} // namespace Form
} // namespace DTF
#endif // DTF_FORM_SCRIPTEXCEPTIONFORM_HPP
