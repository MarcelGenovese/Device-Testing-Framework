#ifndef DTF_FORM_MODULECONTROLFORM_HPP
#define DTF_FORM_MODULECONTROLFORM_HPP

#include <QWidget>
#include "../Request/Request.hpp"
#include "MG/Qt/Overlay.hpp"

namespace DTF {
namespace Form {

namespace Ui {
class ModuleControlForm;
}

class ModuleControlForm : public QWidget
{
    Q_OBJECT

public:
    explicit ModuleControlForm(QWidget *parent = 0);
    ~ModuleControlForm();

private slots:
    void on_pushButton_clicked();

private:
    Ui::ModuleControlForm *m_ui;
    bool m_lockEdit = false;
    bool m_firstLoad = true;

    MG::Qt::Overlay m_overlay;
};


} // namespace Form
} // namespace DTF
#endif // DTF_FORM_MODULECONTROLFORM_HPP
