#ifndef DTF_FORM_DESIGNERFORM_HPP
#define DTF_FORM_DESIGNERFORM_HPP

#include <QWidget>
#include "Model/ProgramModel.hpp"
#include <QMap>

namespace DTF {
namespace Form {

namespace Ui {
class DesignerForm;
}

class DesignerForm : public QWidget
{
    Q_OBJECT

public:
    explicit DesignerForm(Model::ProgramModel program, QWidget *parent = 0);
    ~DesignerForm();

private:
    Ui::DesignerForm *ui;
    Model::ProgramModel m_program;

    static QMap<quint32, DesignerForm*> m_instances;
};


} // namespace Form
} // namespace DTF
#endif // DTF_FORM_DESIGNERFORM_HPP
